      * ==================================================================
      * COPYBOOK : BINS01PG - AMER STORAGE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINS01PG.
           05  BINS-REC-TYPE        PIC X(2).
           05  BINS-BINDER-NO             PIC X(12).
           05  BINS-STORAGE-REF           PIC X(12).
           05  BINS-SURVEYOR-REF          PIC X(12).
           05  BINS-VESSEL-NAME           PIC X(40).
           05  BINS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINS-CARGO-CLASS           PIC X(4).
           05  BINS-PRIORITY              PIC S9(9) COMP.
           05  BINS-CONTACT-EMAIL         PIC X(80).
           05  BINS-STATUS-CODE           PIC X(3).
           05  BINS-FILLER          PIC X(20).
