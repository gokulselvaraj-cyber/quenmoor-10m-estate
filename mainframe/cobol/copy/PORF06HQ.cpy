      * ==================================================================
      * COPYBOOK : PORF06HQ - AMER1FLEET PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORF06HQ.
           05  PORF-REC-TYPE        PIC X(2).
           05  PORF-PORT-NO               PIC X(12).
           05  PORF-FLEET-REF             PIC X(12).
           05  PORF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORF-REMARKS               PIC X(120).
           05  PORF-BROKER-REF            PIC X(14).
           05  PORF-STATUS-CODE           PIC X(3).
           05  PORF-TREATY-REF            PIC X(12).
           05  PORF-VESSEL-NAME           PIC X(40).
           05  PORF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORF-CONTACT-EMAIL         PIC X(80).
           05  PORF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORF-FILLER          PIC X(30).
