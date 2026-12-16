      * ==================================================================
      * COPYBOOK : BINI013S - EMEA INLAND BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINI013S.
           05  BINI-REC-TYPE        PIC X(2).
           05  BINI-BINDER-NO             PIC X(12).
           05  BINI-INLAND-REF            PIC X(12).
           05  BINI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINI-LIEN-FLAG             PIC X.
           05  BINI-VOYAGE-REF            PIC X(16).
           05  BINI-CREATED-TS            PIC X(26).
           05  BINI-EXPIRY-DATE           PIC 9(8).
           05  BINI-EXPIRY-DATE-R REDEFINES BINI-EXPIRY-DATE.
               10  BINI-YYYY  PIC 9(4).
               10  BINI-MM    PIC 99.
               10  BINI-DD    PIC 99.
           05  BINI-SURVEYOR-REF          PIC X(12).
           05  BINI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINI-STATUS-CODE           PIC X(3).
           05  BINI-FILLER          PIC X(32).
