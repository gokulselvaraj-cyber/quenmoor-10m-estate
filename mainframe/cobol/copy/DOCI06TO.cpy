      * ==================================================================
      * COPYBOOK : DOCI06TO - NORDIC1INLAND DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCI06TO.
           05  DOCI-REC-TYPE        PIC X(2).
           05  DOCI-DOCUMENT-NO           PIC X(12).
           05  DOCI-INLAND-REF            PIC X(12).
           05  DOCI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCI-LINE-COUNT            PIC S9(9) COMP.
           05  DOCI-APPROVED-FLAG         PIC X.
           05  DOCI-CURRENCY-CODE         PIC X(3).
           05  DOCI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCI-UPDATED-TS            PIC X(26).
           05  DOCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCI-INSURED-NAME          PIC X(60).
           05  DOCI-VOYAGE-REF            PIC X(16).
           05  DOCI-QUANTITY              PIC S9(9) COMP.
           05  DOCI-COUNTRY-CODE          PIC X(2).
           05  DOCI-FILLER          PIC X(28).
