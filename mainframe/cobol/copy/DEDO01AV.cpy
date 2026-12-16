      * ==================================================================
      * COPYBOOK : DEDO01AV - APAC OFFSHORE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDO01AV.
           05  DEDO-REC-TYPE        PIC X(2).
           05  DEDO-DEDUCTIBLE-NO         PIC X(12).
           05  DEDO-OFFSHORE-REF          PIC X(16).
           05  DEDO-EXPIRY-DATE           PIC 9(8).
           05  DEDO-EXPIRY-DATE-R REDEFINES DEDO-EXPIRY-DATE.
               10  DEDO-YYYY  PIC 9(4).
               10  DEDO-MM    PIC 99.
               10  DEDO-DD    PIC 99.
           05  DEDO-PRIORITY              PIC S9(9) COMP.
           05  DEDO-CREATED-BY            PIC X(12).
           05  DEDO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDO-INSURED-NAME          PIC X(60).
           05  DEDO-STATUS-CODE           PIC X(3).
           05  DEDO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDO-VOYAGE-REF            PIC X(16).
           05  DEDO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDO-BROKER-REF            PIC X(14).
           05  DEDO-FILLER          PIC X(23).
