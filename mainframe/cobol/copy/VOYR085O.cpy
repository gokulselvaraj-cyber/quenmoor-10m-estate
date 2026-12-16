      * ==================================================================
      * COPYBOOK : VOYR085O - GULF1REINSURANCE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYR085O.
           05  VOYR-REC-TYPE        PIC X(2).
           05  VOYR-VOYAGE-NO             PIC X(12).
           05  VOYR-REINSURANCE-REF       PIC X(16).
           05  VOYR-EXPIRY-DATE           PIC 9(8).
           05  VOYR-EXPIRY-DATE-R REDEFINES VOYR-EXPIRY-DATE.
               10  VOYR-YYYY  PIC 9(4).
               10  VOYR-MM    PIC 99.
               10  VOYR-DD    PIC 99.
           05  VOYR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYR-COUNTRY-CODE          PIC X(2).
           05  VOYR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYR-APPROVED-FLAG         PIC X.
           05  VOYR-EFFECTIVE-DATE        PIC 9(8).
           05  VOYR-EFFECTIVE-DATE-R REDEFINES VOYR-EFFECTIVE-DATE.
               10  VOYR-YYYY  PIC 9(4).
               10  VOYR-MM    PIC 99.
               10  VOYR-DD    PIC 99.
           05  VOYR-CREATED-BY            PIC X(12).
           05  VOYR-REMARKS               PIC X(120).
           05  VOYR-FILLER          PIC X(28).
