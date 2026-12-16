      * ==================================================================
      * COPYBOOK : JOUB048E - BALTIC BROKER JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUB048E.
           05  JOUB-REC-TYPE        PIC X(2).
           05  JOUB-JOURNAL-NO            PIC X(12).
           05  JOUB-BROKER-REF            PIC X(10).
           05  JOUB-CARGO-CLASS           PIC X(4).
           05  JOUB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUB-TREATY-REF            PIC X(12).
           05  JOUB-APPROVED-FLAG         PIC X.
           05  JOUB-QUANTITY              PIC S9(9) COMP.
           05  JOUB-CREATED-BY            PIC X(12).
           05  JOUB-UPDATED-TS            PIC X(26).
           05  JOUB-CANCELLED-FLAG        PIC X.
           05  JOUB-LIEN-FLAG             PIC X.
           05  JOUB-STATUS-CODE           PIC X(3).
           05  JOUB-PERIL-CODE            PIC X(4).
           05  JOUB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUB-FILLER          PIC X(30).
