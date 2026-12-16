      * ==================================================================
      * COPYBOOK : POLF010O - EMEA FLEET POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLF010O.
           05  POLF-REC-TYPE        PIC X(2).
           05  POLF-POLICY-NO             PIC X(12).
           05  POLF-FLEET-REF             PIC X(10).
           05  POLF-LINE-COUNT            PIC S9(9) COMP.
           05  POLF-CARGO-CLASS           PIC X(4).
           05  POLF-BROKER-REF            PIC X(14).
           05  POLF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLF-PERIL-CODE            PIC X(4).
           05  POLF-SURVEYOR-REF          PIC X(12).
           05  POLF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLF-FILLER          PIC X(16).
