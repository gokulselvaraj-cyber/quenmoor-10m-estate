      * ==================================================================
      * COPYBOOK : ENDS07QH - IBERIA1STORAGE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDS07QH.
           05  ENDS-REC-TYPE        PIC X(2).
           05  ENDS-ENDORSEMENT-NO        PIC X(12).
           05  ENDS-STORAGE-REF           PIC X(12).
           05  ENDS-CONTACT-EMAIL         PIC X(80).
           05  ENDS-BROKER-REF            PIC X(14).
           05  ENDS-PRIORITY              PIC S9(9) COMP.
           05  ENDS-SETTLEMENT-DATE       PIC 9(8).
           05  ENDS-SETTLEMENT-DATE-R REDEFINES ENDS-SETTLEMENT-DATE.
               10  ENDS-YYYY  PIC 9(4).
               10  ENDS-MM    PIC 99.
               10  ENDS-DD    PIC 99.
           05  ENDS-TREATY-REF            PIC X(12).
           05  ENDS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDS-SURVEYOR-REF          PIC X(12).
           05  ENDS-REMARKS               PIC X(120).
           05  ENDS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDS-LINE-COUNT            PIC S9(9) COMP.
           05  ENDS-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDS-FILLER          PIC X(33).
