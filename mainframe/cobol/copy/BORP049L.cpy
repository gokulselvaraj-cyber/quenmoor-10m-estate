      * ==================================================================
      * COPYBOOK : BORP049L - BALTIC PROJECT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORP049L.
           05  BORP-REC-TYPE        PIC X(2).
           05  BORP-BORDEREAU-NO          PIC X(12).
           05  BORP-PROJECT-REF           PIC X(16).
           05  BORP-STATUS-CODE           PIC X(3).
           05  BORP-PORT-OF-LOADING       PIC X(5).
           05  BORP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORP-SURVEYOR-REF          PIC X(12).
           05  BORP-LIEN-FLAG             PIC X.
           05  BORP-INSURED-NAME          PIC X(60).
           05  BORP-EFFECTIVE-DATE        PIC 9(8).
           05  BORP-EFFECTIVE-DATE-R REDEFINES BORP-EFFECTIVE-DATE.
               10  BORP-YYYY  PIC 9(4).
               10  BORP-MM    PIC 99.
               10  BORP-DD    PIC 99.
           05  BORP-PERIL-CODE            PIC X(4).
           05  BORP-PORT-OF-DISCHARGE     PIC X(5).
           05  BORP-UPDATED-TS            PIC X(26).
           05  BORP-FILLER          PIC X(25).
