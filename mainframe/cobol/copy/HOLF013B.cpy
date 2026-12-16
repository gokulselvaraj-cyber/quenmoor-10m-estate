      * ==================================================================
      * COPYBOOK : HOLF013B - EMEA FLEET HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLF013B.
           05  HOLF-REC-TYPE        PIC X(2).
           05  HOLF-HOLD-NO               PIC X(12).
           05  HOLF-FLEET-REF             PIC X(12).
           05  HOLF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLF-TREATY-REF            PIC X(12).
           05  HOLF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLF-UPDATED-TS            PIC X(26).
           05  HOLF-CONTACT-EMAIL         PIC X(80).
           05  HOLF-STATUS-CODE           PIC X(3).
           05  HOLF-PERIL-CODE            PIC X(4).
           05  HOLF-FILLER          PIC X(39).
