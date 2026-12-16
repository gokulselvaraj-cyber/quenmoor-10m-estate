      * ==================================================================
      * COPYBOOK : POLS02YO - IBERIA STORAGE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLS02YO.
           05  POLS-REC-TYPE        PIC X(2).
           05  POLS-POLICY-NO             PIC X(12).
           05  POLS-STORAGE-REF           PIC X(10).
           05  POLS-REMARKS               PIC X(120).
           05  POLS-CANCELLED-FLAG        PIC X.
           05  POLS-CURRENCY-CODE         PIC X(3).
           05  POLS-STATUS-CODE           PIC X(3).
           05  POLS-UPDATED-TS            PIC X(26).
           05  POLS-CREATED-BY            PIC X(12).
           05  POLS-SURVEYOR-REF          PIC X(12).
           05  POLS-INSURED-NAME          PIC X(60).
           05  POLS-BROKER-REF            PIC X(14).
           05  POLS-FILLER          PIC X(16).
