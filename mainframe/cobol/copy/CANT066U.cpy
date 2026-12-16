      * ==================================================================
      * COPYBOOK : CANT066U - AMER1TRANSIT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANT066U.
           05  CANT-REC-TYPE        PIC X(2).
           05  CANT-CANCELLATION-NO       PIC X(12).
           05  CANT-TRANSIT-REF           PIC X(12).
           05  CANT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANT-CARGO-CLASS           PIC X(4).
           05  CANT-BROKER-REF            PIC X(14).
           05  CANT-STATUS-CODE           PIC X(3).
           05  CANT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANT-CURRENCY-CODE         PIC X(3).
           05  CANT-LINE-COUNT            PIC S9(9) COMP.
           05  CANT-FILLER          PIC X(22).
