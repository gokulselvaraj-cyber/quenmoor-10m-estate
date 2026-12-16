      * ==================================================================
      * COPYBOOK : EXCH08A3 - GULF1HULL EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH08A3.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCESS-NO             PIC X(12).
           05  EXCH-HULL-REF              PIC X(16).
           05  EXCH-CONTACT-EMAIL         PIC X(80).
           05  EXCH-STATUS-CODE           PIC X(3).
           05  EXCH-BROKER-REF            PIC X(14).
           05  EXCH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-CURRENCY-CODE         PIC X(3).
           05  EXCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCH-SURVEYOR-REF          PIC X(12).
           05  EXCH-FILLER          PIC X(19).
