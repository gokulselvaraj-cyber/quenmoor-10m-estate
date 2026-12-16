      * ==================================================================
      * COPYBOOK : RENH01IH - APAC HULL RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENH01IH.
           05  RENH-REC-TYPE        PIC X(2).
           05  RENH-RENEWAL-NO            PIC X(12).
           05  RENH-HULL-REF              PIC X(10).
           05  RENH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENH-COUNTRY-CODE          PIC X(2).
           05  RENH-CANCELLED-FLAG        PIC X.
           05  RENH-CREATED-TS            PIC X(26).
           05  RENH-BROKER-REF            PIC X(14).
           05  RENH-LIEN-FLAG             PIC X.
           05  RENH-LINE-COUNT            PIC S9(9) COMP.
           05  RENH-CREATED-BY            PIC X(12).
           05  RENH-PERIL-CODE            PIC X(4).
           05  RENH-CONTACT-EMAIL         PIC X(80).
           05  RENH-FILLER          PIC X(33).
