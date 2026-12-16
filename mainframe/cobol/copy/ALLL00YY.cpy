      * ==================================================================
      * COPYBOOK : ALLL00YY - EMEA LIABILITY ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLL00YY.
           05  ALLL-REC-TYPE        PIC X(2).
           05  ALLL-ALLOCATION-NO         PIC X(12).
           05  ALLL-LIABILITY-REF         PIC X(16).
           05  ALLL-REMARKS               PIC X(120).
           05  ALLL-LINE-COUNT            PIC S9(9) COMP.
           05  ALLL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLL-STATUS-CODE           PIC X(3).
           05  ALLL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLL-VOYAGE-REF            PIC X(16).
           05  ALLL-TREATY-REF            PIC X(12).
           05  ALLL-CARGO-CLASS           PIC X(4).
           05  ALLL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLL-CREATED-BY            PIC X(12).
           05  ALLL-FILLER          PIC X(26).
