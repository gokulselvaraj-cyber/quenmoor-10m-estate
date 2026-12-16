      * ==================================================================
      * COPYBOOK : SLIT06ST - NORDIC1TRANSIT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIT06ST.
           05  SLIT-REC-TYPE        PIC X(2).
           05  SLIT-SLIP-NO               PIC X(12).
           05  SLIT-TRANSIT-REF           PIC X(12).
           05  SLIT-BROKER-REF            PIC X(14).
           05  SLIT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIT-TREATY-REF            PIC X(12).
           05  SLIT-PORT-OF-LOADING       PIC X(5).
           05  SLIT-COUNTRY-CODE          PIC X(2).
           05  SLIT-PERIL-CODE            PIC X(4).
           05  SLIT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIT-PRIORITY              PIC S9(9) COMP.
           05  SLIT-FILLER          PIC X(21).
