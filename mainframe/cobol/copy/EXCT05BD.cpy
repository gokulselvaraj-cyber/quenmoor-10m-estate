      * ==================================================================
      * COPYBOOK : EXCT05BD - EMEA1TRANSIT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT05BD.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCLUSION-NO          PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(16).
           05  EXCT-STATUS-CODE           PIC X(3).
           05  EXCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCT-CANCELLED-FLAG        PIC X.
           05  EXCT-VESSEL-NAME           PIC X(40).
           05  EXCT-LINE-COUNT            PIC S9(9) COMP.
           05  EXCT-CARGO-CLASS           PIC X(4).
           05  EXCT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCT-FILLER          PIC X(17).
