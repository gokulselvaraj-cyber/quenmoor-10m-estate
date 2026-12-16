      * ==================================================================
      * COPYBOOK : MANP00AB - PROJECT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANP00AB.
           05  MANP-REC-TYPE        PIC X(2).
           05  MANP-MANIFEST-NO           PIC X(12).
           05  MANP-PROJECT-REF           PIC X(16).
           05  MANP-INSURED-NAME          PIC X(60).
           05  MANP-SURVEYOR-REF          PIC X(12).
           05  MANP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANP-VOYAGE-REF            PIC X(16).
           05  MANP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANP-CURRENCY-CODE         PIC X(3).
           05  MANP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANP-LINE-COUNT            PIC S9(9) COMP.
           05  MANP-QUANTITY              PIC S9(9) COMP.
           05  MANP-COUNTRY-CODE          PIC X(2).
           05  MANP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANP-PORT-OF-LOADING       PIC X(5).
           05  MANP-FILLER          PIC X(27).
