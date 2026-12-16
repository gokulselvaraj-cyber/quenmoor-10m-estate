      * ==================================================================
      * COPYBOOK : POLF00GO - FLEET POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLF00GO.
           05  POLF-REC-TYPE        PIC X(2).
           05  POLF-POLICY-NO             PIC X(12).
           05  POLF-FLEET-REF             PIC X(12).
           05  POLF-REMARKS               PIC X(120).
           05  POLF-APPROVED-FLAG         PIC X.
           05  POLF-COUNTRY-CODE          PIC X(2).
           05  POLF-VESSEL-NAME           PIC X(40).
           05  POLF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLF-CREATED-TS            PIC X(26).
           05  POLF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLF-LINE-COUNT            PIC S9(9) COMP.
           05  POLF-FILLER          PIC X(16).
