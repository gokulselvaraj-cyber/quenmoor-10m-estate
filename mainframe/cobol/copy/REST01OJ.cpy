      * ==================================================================
      * COPYBOOK : REST01OJ - AMER TRANSIT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REST01OJ.
           05  REST-REC-TYPE        PIC X(2).
           05  REST-RESERVE-NO            PIC X(12).
           05  REST-TRANSIT-REF           PIC X(10).
           05  REST-QUANTITY              PIC S9(9) COMP.
           05  REST-CANCELLED-FLAG        PIC X.
           05  REST-TREATY-REF            PIC X(12).
           05  REST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REST-CREATED-BY            PIC X(12).
           05  REST-UPDATED-TS            PIC X(26).
           05  REST-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REST-CARGO-CLASS           PIC X(4).
           05  REST-FILLER          PIC X(35).
