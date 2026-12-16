      * ==================================================================
      * COPYBOOK : TRER0008 - REINSURANCE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRER0008.
           05  TRER-REC-TYPE        PIC X(2).
           05  TRER-TREATY-NO             PIC X(12).
           05  TRER-REINSURANCE-REF       PIC X(12).
           05  TRER-CARGO-CLASS           PIC X(4).
           05  TRER-PERIL-CODE            PIC X(4).
           05  TRER-SURVEYOR-REF          PIC X(12).
           05  TRER-LINE-COUNT            PIC S9(9) COMP.
           05  TRER-REMARKS               PIC X(120).
           05  TRER-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TRER-CURRENCY-CODE         PIC X(3).
           05  TRER-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TRER-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TRER-FILLER          PIC X(24).
