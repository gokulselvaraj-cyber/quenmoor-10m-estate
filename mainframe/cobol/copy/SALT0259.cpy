      * ==================================================================
      * COPYBOOK : SALT0259 - AMER TRANSIT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALT0259.
           05  SALT-REC-TYPE        PIC X(2).
           05  SALT-SALVAGE-NO            PIC X(12).
           05  SALT-TRANSIT-REF           PIC X(16).
           05  SALT-TREATY-REF            PIC X(12).
           05  SALT-VOYAGE-REF            PIC X(16).
           05  SALT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALT-LINE-COUNT            PIC S9(9) COMP.
           05  SALT-VESSEL-NAME           PIC X(40).
           05  SALT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALT-FILLER          PIC X(37).
