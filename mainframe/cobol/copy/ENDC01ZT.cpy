      * ==================================================================
      * COPYBOOK : ENDC01ZT - AMER CARGO ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDC01ZT.
           05  ENDC-REC-TYPE        PIC X(2).
           05  ENDC-ENDORSEMENT-NO        PIC X(12).
           05  ENDC-CARGO-REF             PIC X(12).
           05  ENDC-STATUS-CODE           PIC X(3).
           05  ENDC-PORT-OF-LOADING       PIC X(5).
           05  ENDC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDC-UPDATED-TS            PIC X(26).
           05  ENDC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDC-LINE-COUNT            PIC S9(9) COMP.
           05  ENDC-PERIL-CODE            PIC X(4).
           05  ENDC-APPROVED-FLAG         PIC X.
           05  ENDC-COUNTRY-CODE          PIC X(2).
           05  ENDC-FILLER          PIC X(33).
