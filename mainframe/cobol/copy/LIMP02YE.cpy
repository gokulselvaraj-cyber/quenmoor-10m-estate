      * ==================================================================
      * COPYBOOK : LIMP02YE - IBERIA PROJECT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMP02YE.
           05  LIMP-REC-TYPE        PIC X(2).
           05  LIMP-LIMIT-NO              PIC X(12).
           05  LIMP-PROJECT-REF           PIC X(12).
           05  LIMP-SURVEYOR-REF          PIC X(12).
           05  LIMP-CURRENCY-CODE         PIC X(3).
           05  LIMP-REMARKS               PIC X(120).
           05  LIMP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMP-QUANTITY              PIC S9(9) COMP.
           05  LIMP-STATUS-CODE           PIC X(3).
           05  LIMP-CARGO-CLASS           PIC X(4).
           05  LIMP-FILLER          PIC X(30).
