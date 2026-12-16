      * ==================================================================
      * COPYBOOK : ACCP02KY - NORDIC PROJECT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCP02KY.
           05  ACCP-REC-TYPE        PIC X(2).
           05  ACCP-ACCUMULATION-NO       PIC X(12).
           05  ACCP-PROJECT-REF           PIC X(12).
           05  ACCP-SURVEYOR-REF          PIC X(12).
           05  ACCP-STATUS-CODE           PIC X(3).
           05  ACCP-CANCELLED-FLAG        PIC X.
           05  ACCP-VOYAGE-REF            PIC X(16).
           05  ACCP-EXPIRY-DATE           PIC 9(8).
           05  ACCP-EXPIRY-DATE-R REDEFINES ACCP-EXPIRY-DATE.
               10  ACCP-YYYY  PIC 9(4).
               10  ACCP-MM    PIC 99.
               10  ACCP-DD    PIC 99.
           05  ACCP-CREATED-TS            PIC X(26).
           05  ACCP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCP-QUANTITY              PIC S9(9) COMP.
           05  ACCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCP-COUNTRY-CODE          PIC X(2).
           05  ACCP-FILLER          PIC X(26).
