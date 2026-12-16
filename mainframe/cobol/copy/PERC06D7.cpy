      * ==================================================================
      * COPYBOOK : PERC06D7 - AMER1CARGO PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERC06D7.
           05  PERC-REC-TYPE        PIC X(2).
           05  PERC-PERIL-NO              PIC X(12).
           05  PERC-CARGO-REF             PIC X(16).
           05  PERC-APPROVED-FLAG         PIC X.
           05  PERC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERC-VOYAGE-REF            PIC X(16).
           05  PERC-REMARKS               PIC X(120).
           05  PERC-PORT-OF-DISCHARGE     PIC X(5).
           05  PERC-LIEN-FLAG             PIC X.
           05  PERC-CONTACT-EMAIL         PIC X(80).
           05  PERC-UPDATED-TS            PIC X(26).
           05  PERC-BROKER-REF            PIC X(14).
           05  PERC-STATUS-CODE           PIC X(3).
           05  PERC-CARGO-CLASS           PIC X(4).
           05  PERC-CREATED-BY            PIC X(12).
           05  PERC-FILLER          PIC X(35).
