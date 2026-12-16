      * ==================================================================
      * COPYBOOK : DOCI01TO - AMER INLAND DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCI01TO.
           05  DOCI-REC-TYPE        PIC X(2).
           05  DOCI-DOCUMENT-NO           PIC X(12).
           05  DOCI-INLAND-REF            PIC X(10).
           05  DOCI-CONTACT-EMAIL         PIC X(80).
           05  DOCI-PERIL-CODE            PIC X(4).
           05  DOCI-CURRENCY-CODE         PIC X(3).
           05  DOCI-QUANTITY              PIC S9(9) COMP.
           05  DOCI-LINE-COUNT            PIC S9(9) COMP.
           05  DOCI-LIEN-FLAG             PIC X.
           05  DOCI-VESSEL-NAME           PIC X(40).
           05  DOCI-SETTLEMENT-DATE       PIC 9(8).
           05  DOCI-SETTLEMENT-DATE-R REDEFINES DOCI-SETTLEMENT-DATE.
               10  DOCI-YYYY  PIC 9(4).
               10  DOCI-MM    PIC 99.
               10  DOCI-DD    PIC 99.
           05  DOCI-INSURED-NAME          PIC X(60).
           05  DOCI-CREATED-BY            PIC X(12).
           05  DOCI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCI-FILLER          PIC X(28).
