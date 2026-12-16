      * ==================================================================
      * COPYBOOK : ADJT04PE - LEVANT TRANSIT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJT04PE.
           05  ADJT-REC-TYPE        PIC X(2).
           05  ADJT-ADJUSTER-NO           PIC X(12).
           05  ADJT-TRANSIT-REF           PIC X(10).
           05  ADJT-SURVEYOR-REF          PIC X(12).
           05  ADJT-LINE-COUNT            PIC S9(9) COMP.
           05  ADJT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJT-STATUS-CODE           PIC X(3).
           05  ADJT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJT-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJT-CREATED-BY            PIC X(12).
           05  ADJT-REMARKS               PIC X(120).
           05  ADJT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJT-TREATY-REF            PIC X(12).
           05  ADJT-FILLER          PIC X(18).
