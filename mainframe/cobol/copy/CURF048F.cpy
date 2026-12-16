      * ==================================================================
      * COPYBOOK : CURF048F - BALTIC FLEET CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURF048F.
           05  CURF-REC-TYPE        PIC X(2).
           05  CURF-CURRENCY-NO           PIC X(12).
           05  CURF-FLEET-REF             PIC X(10).
           05  CURF-TREATY-REF            PIC X(12).
           05  CURF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURF-PORT-OF-LOADING       PIC X(5).
           05  CURF-QUANTITY              PIC S9(9) COMP.
           05  CURF-UPDATED-TS            PIC X(26).
           05  CURF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURF-LINE-COUNT            PIC S9(9) COMP.
           05  CURF-CONTACT-EMAIL         PIC X(80).
           05  CURF-COUNTRY-CODE          PIC X(2).
           05  CURF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURF-STATUS-CODE           PIC X(3).
           05  CURF-FILLER          PIC X(31).
