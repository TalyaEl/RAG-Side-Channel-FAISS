import faiss
from sentence_transformers import SentenceTransformer
import time
import numpy as np

print("victim - creating RAG database")
transformer_model = SentenceTransformer('all-MiniLM-L6-v2')
# generating the data
sentences = [f"Secret Data {i}" for i in range(100)]
# converting sentences to vectors
vectors = transformer_model.encode(sentences).astype('float32')
dimension = vectors.shape[1] # length of each vector

# distances between vectors
scale = faiss.IndexFlatL2(dimension)
ngroups = 4
# the index chose a group for each vector
index = faiss.IndexIVFFlat(scale, dimension, ngroups)
index.train(vectors)
index.add(vectors)

print("RAG database is ready")

try:
    while True:
        query = input("Enter your query: ")
        query_vector = transformer_model.encode([query]).astype('float32')
        # search the 5 most similar vectors
        D, I = index.search(query_vector, k=5)
        print(f"distances: {D}")
        print(f"indices: {I}")
        
except KeyboardInterrupt:
    print("\nExiting")