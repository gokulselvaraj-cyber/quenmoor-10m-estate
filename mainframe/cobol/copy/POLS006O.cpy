      * ==================================================================
      * COPYBOOK : POLS006O - STORAGE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLS006O.
           05  POLS-REC-TYPE        PIC X(2).
           05  POLS-POLICY-NO             PIC X(12).
           05  POLS-STORAGE-REF           PIC X(16).
           05  POLS-SETTLEMENT-DATE       PIC 9(8).
           05  POLS-SETTLEMENT-DATE-R REDEFINES POLS-SETTLEMENT-DATE.
               10  POLS-YYYY  PIC 9(4).
               10  POLS-MM    PIC 99.
               10  POLS-DD    PIC 99.
           05  POLS-VESSEL-NAME           PIC X(40).
           05  POLS-STATUS-CODE           PIC X(3).
           05  POLS-APPROVED-FLAG         PIC X.
           05  POLS-CONTACT-EMAIL         PIC X(80).
           05  POLS-LIEN-FLAG             PIC X.
           05  POLS-INSURED-NAME          PIC X(60).
           05  POLS-FILLER          PIC X(16).
