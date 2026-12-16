      * ==================================================================
      * COPYBOOK : VOYO062O - APAC1OFFSHORE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYO062O.
           05  VOYO-REC-TYPE        PIC X(2).
           05  VOYO-VOYAGE-NO             PIC X(12).
           05  VOYO-OFFSHORE-REF          PIC X(12).
           05  VOYO-CANCELLED-FLAG        PIC X.
           05  VOYO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYO-CREATED-TS            PIC X(26).
           05  VOYO-CREATED-BY            PIC X(12).
           05  VOYO-STATUS-CODE           PIC X(3).
           05  VOYO-SURVEYOR-REF          PIC X(12).
           05  VOYO-SETTLEMENT-DATE       PIC 9(8).
           05  VOYO-SETTLEMENT-DATE-R REDEFINES VOYO-SETTLEMENT-DATE.
               10  VOYO-YYYY  PIC 9(4).
               10  VOYO-MM    PIC 99.
               10  VOYO-DD    PIC 99.
           05  VOYO-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYO-COUNTRY-CODE          PIC X(2).
           05  VOYO-FILLER          PIC X(16).
