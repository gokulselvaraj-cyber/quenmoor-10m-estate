      * ==================================================================
      * COPYBOOK : ENDI02OT - NORDIC INLAND ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDI02OT.
           05  ENDI-REC-TYPE        PIC X(2).
           05  ENDI-ENDORSEMENT-NO        PIC X(12).
           05  ENDI-INLAND-REF            PIC X(16).
           05  ENDI-VESSEL-NAME           PIC X(40).
           05  ENDI-QUANTITY              PIC S9(9) COMP.
           05  ENDI-SURVEYOR-REF          PIC X(12).
           05  ENDI-SETTLEMENT-DATE       PIC 9(8).
           05  ENDI-SETTLEMENT-DATE-R REDEFINES ENDI-SETTLEMENT-DATE.
               10  ENDI-YYYY  PIC 9(4).
               10  ENDI-MM    PIC 99.
               10  ENDI-DD    PIC 99.
           05  ENDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDI-LINE-COUNT            PIC S9(9) COMP.
           05  ENDI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDI-CONTACT-EMAIL         PIC X(80).
           05  ENDI-CREATED-BY            PIC X(12).
           05  ENDI-FILLER          PIC X(21).
