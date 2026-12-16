      * ==================================================================
      * COPYBOOK : CLAT0821 - GULF1TRANSIT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT0821.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAIM-NO              PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(16).
           05  CLAT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAT-PERIL-CODE            PIC X(4).
           05  CLAT-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAT-EFFECTIVE-DATE        PIC 9(8).
           05  CLAT-EFFECTIVE-DATE-R REDEFINES CLAT-EFFECTIVE-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-CREATED-BY            PIC X(12).
           05  CLAT-BROKER-REF            PIC X(14).
           05  CLAT-COUNTRY-CODE          PIC X(2).
           05  CLAT-PORT-OF-LOADING       PIC X(5).
           05  CLAT-LINE-COUNT            PIC S9(9) COMP.
           05  CLAT-LIEN-FLAG             PIC X.
           05  CLAT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAT-FILLER          PIC X(17).
