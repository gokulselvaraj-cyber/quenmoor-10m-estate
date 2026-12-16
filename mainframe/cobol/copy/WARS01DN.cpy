      * ==================================================================
      * COPYBOOK : WARS01DN - APAC STORAGE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARS01DN.
           05  WARS-REC-TYPE        PIC X(2).
           05  WARS-WARRANTY-NO           PIC X(12).
           05  WARS-STORAGE-REF           PIC X(12).
           05  WARS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARS-PORT-OF-LOADING       PIC X(5).
           05  WARS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARS-CURRENCY-CODE         PIC X(3).
           05  WARS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARS-PERIL-CODE            PIC X(4).
           05  WARS-LINE-COUNT            PIC S9(9) COMP.
           05  WARS-CONTACT-EMAIL         PIC X(80).
           05  WARS-FILLER          PIC X(27).
