      * ==================================================================
      * COPYBOOK : ROUL01Z0 - AMER LIABILITY ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUL01Z0.
           05  ROUL-REC-TYPE        PIC X(2).
           05  ROUL-ROUTE-NO              PIC X(12).
           05  ROUL-LIABILITY-REF         PIC X(12).
           05  ROUL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUL-STATUS-CODE           PIC X(3).
           05  ROUL-PORT-OF-LOADING       PIC X(5).
           05  ROUL-PERIL-CODE            PIC X(4).
           05  ROUL-CONTACT-EMAIL         PIC X(80).
           05  ROUL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUL-TREATY-REF            PIC X(12).
           05  ROUL-CARGO-CLASS           PIC X(4).
           05  ROUL-PRIORITY              PIC S9(9) COMP.
           05  ROUL-FILLER          PIC X(28).
