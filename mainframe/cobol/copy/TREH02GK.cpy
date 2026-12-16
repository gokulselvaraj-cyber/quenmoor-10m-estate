      * ==================================================================
      * COPYBOOK : TREH02GK - NORDIC HULL TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREH02GK.
           05  TREH-REC-TYPE        PIC X(2).
           05  TREH-TREATY-NO             PIC X(12).
           05  TREH-HULL-REF              PIC X(16).
           05  TREH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREH-CONTACT-EMAIL         PIC X(80).
           05  TREH-VESSEL-NAME           PIC X(40).
           05  TREH-CARGO-CLASS           PIC X(4).
           05  TREH-CREATED-TS            PIC X(26).
           05  TREH-CANCELLED-FLAG        PIC X.
           05  TREH-SURVEYOR-REF          PIC X(12).
           05  TREH-PERIL-CODE            PIC X(4).
           05  TREH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREH-FILLER          PIC X(36).
