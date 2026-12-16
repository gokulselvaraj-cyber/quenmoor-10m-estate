      * ==================================================================
      * COPYBOOK : MANO05KB - APAC1OFFSHORE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANO05KB.
           05  MANO-REC-TYPE        PIC X(2).
           05  MANO-MANIFEST-NO           PIC X(12).
           05  MANO-OFFSHORE-REF          PIC X(12).
           05  MANO-BROKER-REF            PIC X(14).
           05  MANO-VOYAGE-REF            PIC X(16).
           05  MANO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANO-EXPIRY-DATE           PIC 9(8).
           05  MANO-EXPIRY-DATE-R REDEFINES MANO-EXPIRY-DATE.
               10  MANO-YYYY  PIC 9(4).
               10  MANO-MM    PIC 99.
               10  MANO-DD    PIC 99.
           05  MANO-LINE-COUNT            PIC S9(9) COMP.
           05  MANO-COUNTRY-CODE          PIC X(2).
           05  MANO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANO-EFFECTIVE-DATE        PIC 9(8).
           05  MANO-EFFECTIVE-DATE-R REDEFINES MANO-EFFECTIVE-DATE.
               10  MANO-YYYY  PIC 9(4).
               10  MANO-MM    PIC 99.
               10  MANO-DD    PIC 99.
           05  MANO-CREATED-TS            PIC X(26).
           05  MANO-STATUS-CODE           PIC X(3).
           05  MANO-SURVEYOR-REF          PIC X(12).
           05  MANO-FILLER          PIC X(27).
