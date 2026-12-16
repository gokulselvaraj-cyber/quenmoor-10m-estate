      * ==================================================================
      * COPYBOOK : SHIH01TA - AMER HULL SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIH01TA.
           05  SHIH-REC-TYPE        PIC X(2).
           05  SHIH-SHIPMENT-NO           PIC X(12).
           05  SHIH-HULL-REF              PIC X(12).
           05  SHIH-PERIL-CODE            PIC X(4).
           05  SHIH-CONTACT-EMAIL         PIC X(80).
           05  SHIH-CANCELLED-FLAG        PIC X.
           05  SHIH-EXPIRY-DATE           PIC 9(8).
           05  SHIH-EXPIRY-DATE-R REDEFINES SHIH-EXPIRY-DATE.
               10  SHIH-YYYY  PIC 9(4).
               10  SHIH-MM    PIC 99.
               10  SHIH-DD    PIC 99.
           05  SHIH-TREATY-REF            PIC X(12).
           05  SHIH-LIEN-FLAG             PIC X.
           05  SHIH-VOYAGE-REF            PIC X(16).
           05  SHIH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIH-LINE-COUNT            PIC S9(9) COMP.
           05  SHIH-CARGO-CLASS           PIC X(4).
           05  SHIH-FILLER          PIC X(38).
