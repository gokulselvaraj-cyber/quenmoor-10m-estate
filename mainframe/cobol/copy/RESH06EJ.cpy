      * ==================================================================
      * COPYBOOK : RESH06EJ - AMER1HULL RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESH06EJ.
           05  RESH-REC-TYPE        PIC X(2).
           05  RESH-RESERVE-NO            PIC X(12).
           05  RESH-HULL-REF              PIC X(16).
           05  RESH-TREATY-REF            PIC X(12).
           05  RESH-STATUS-CODE           PIC X(3).
           05  RESH-PERIL-CODE            PIC X(4).
           05  RESH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESH-UPDATED-TS            PIC X(26).
           05  RESH-CONTACT-EMAIL         PIC X(80).
           05  RESH-QUANTITY              PIC S9(9) COMP.
           05  RESH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESH-REMARKS               PIC X(120).
           05  RESH-CANCELLED-FLAG        PIC X.
           05  RESH-LIEN-FLAG             PIC X.
           05  RESH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESH-FILLER          PIC X(35).
