      * ==================================================================
      * COPYBOOK : TREF04JK - LEVANT FLEET TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREF04JK.
           05  TREF-REC-TYPE        PIC X(2).
           05  TREF-TREATY-NO             PIC X(12).
           05  TREF-FLEET-REF             PIC X(16).
           05  TREF-SURVEYOR-REF          PIC X(12).
           05  TREF-UPDATED-TS            PIC X(26).
           05  TREF-LINE-COUNT            PIC S9(9) COMP.
           05  TREF-STATUS-CODE           PIC X(3).
           05  TREF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREF-PORT-OF-LOADING       PIC X(5).
           05  TREF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREF-CURRENCY-CODE         PIC X(3).
           05  TREF-COUNTRY-CODE          PIC X(2).
           05  TREF-FILLER          PIC X(24).
