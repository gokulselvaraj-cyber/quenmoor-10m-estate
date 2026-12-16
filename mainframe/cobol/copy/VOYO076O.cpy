      * ==================================================================
      * COPYBOOK : VOYO076O - NORDIC1OFFSHORE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYO076O.
           05  VOYO-REC-TYPE        PIC X(2).
           05  VOYO-VOYAGE-NO             PIC X(12).
           05  VOYO-OFFSHORE-REF          PIC X(12).
           05  VOYO-EXPIRY-DATE           PIC 9(8).
           05  VOYO-EXPIRY-DATE-R REDEFINES VOYO-EXPIRY-DATE.
               10  VOYO-YYYY  PIC 9(4).
               10  VOYO-MM    PIC 99.
               10  VOYO-DD    PIC 99.
           05  VOYO-COUNTRY-CODE          PIC X(2).
           05  VOYO-CREATED-BY            PIC X(12).
           05  VOYO-SETTLEMENT-DATE       PIC 9(8).
           05  VOYO-SETTLEMENT-DATE-R REDEFINES VOYO-SETTLEMENT-DATE.
               10  VOYO-YYYY  PIC 9(4).
               10  VOYO-MM    PIC 99.
               10  VOYO-DD    PIC 99.
           05  VOYO-REMARKS               PIC X(120).
           05  VOYO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYO-QUANTITY              PIC S9(9) COMP.
           05  VOYO-PRIORITY              PIC S9(9) COMP.
           05  VOYO-BROKER-REF            PIC X(14).
           05  VOYO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYO-FILLER          PIC X(16).
