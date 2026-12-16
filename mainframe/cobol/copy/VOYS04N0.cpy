      * ==================================================================
      * COPYBOOK : VOYS04N0 - LEVANT STORAGE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYS04N0.
           05  VOYS-REC-TYPE        PIC X(2).
           05  VOYS-VOYAGE-NO             PIC X(12).
           05  VOYS-STORAGE-REF           PIC X(12).
           05  VOYS-STATUS-CODE           PIC X(3).
           05  VOYS-BROKER-REF            PIC X(14).
           05  VOYS-APPROVED-FLAG         PIC X.
           05  VOYS-INSURED-NAME          PIC X(60).
           05  VOYS-REMARKS               PIC X(120).
           05  VOYS-CREATED-TS            PIC X(26).
           05  VOYS-SURVEYOR-REF          PIC X(12).
           05  VOYS-LIEN-FLAG             PIC X.
           05  VOYS-FILLER          PIC X(28).
