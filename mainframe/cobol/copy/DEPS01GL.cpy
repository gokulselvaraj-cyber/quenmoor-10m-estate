      * ==================================================================
      * COPYBOOK : DEPS01GL - APAC STORAGE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPS01GL.
           05  DEPS-REC-TYPE        PIC X(2).
           05  DEPS-DEPOT-NO              PIC X(12).
           05  DEPS-STORAGE-REF           PIC X(12).
           05  DEPS-CARGO-CLASS           PIC X(4).
           05  DEPS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPS-REMARKS               PIC X(120).
           05  DEPS-PRIORITY              PIC S9(9) COMP.
           05  DEPS-STATUS-CODE           PIC X(3).
           05  DEPS-CONTACT-EMAIL         PIC X(80).
           05  DEPS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPS-CURRENCY-CODE         PIC X(3).
           05  DEPS-INSURED-NAME          PIC X(60).
           05  DEPS-FILLER          PIC X(37).
