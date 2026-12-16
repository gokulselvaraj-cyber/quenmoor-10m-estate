      * ==================================================================
      * COPYBOOK : ADJL043Q - BALTIC LIABILITY ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJL043Q.
           05  ADJL-REC-TYPE        PIC X(2).
           05  ADJL-ADJUSTER-NO           PIC X(12).
           05  ADJL-LIABILITY-REF         PIC X(12).
           05  ADJL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJL-LIEN-FLAG             PIC X.
           05  ADJL-CARGO-CLASS           PIC X(4).
           05  ADJL-BROKER-REF            PIC X(14).
           05  ADJL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJL-COUNTRY-CODE          PIC X(2).
           05  ADJL-FILLER          PIC X(30).
