      * ==================================================================
      * COPYBOOK : CLAT06Y1 - NORDIC1TRANSIT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT06Y1.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAIM-NO              PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(12).
           05  CLAT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAT-BROKER-REF            PIC X(14).
           05  CLAT-SETTLEMENT-DATE       PIC 9(8).
           05  CLAT-SETTLEMENT-DATE-R REDEFINES CLAT-SETTLEMENT-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-PORT-OF-LOADING       PIC X(5).
           05  CLAT-VOYAGE-REF            PIC X(16).
           05  CLAT-APPROVED-FLAG         PIC X.
           05  CLAT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAT-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAT-EXPIRY-DATE           PIC 9(8).
           05  CLAT-EXPIRY-DATE-R REDEFINES CLAT-EXPIRY-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-COUNTRY-CODE          PIC X(2).
           05  CLAT-STATUS-CODE           PIC X(3).
           05  CLAT-FILLER          PIC X(17).
