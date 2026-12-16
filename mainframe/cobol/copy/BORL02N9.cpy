      * ==================================================================
      * COPYBOOK : BORL02N9 - NORDIC LIABILITY BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORL02N9.
           05  BORL-REC-TYPE        PIC X(2).
           05  BORL-BORDEREAU-NO          PIC X(12).
           05  BORL-LIABILITY-REF         PIC X(10).
           05  BORL-PRIORITY              PIC S9(9) COMP.
           05  BORL-EXPIRY-DATE           PIC 9(8).
           05  BORL-EXPIRY-DATE-R REDEFINES BORL-EXPIRY-DATE.
               10  BORL-YYYY  PIC 9(4).
               10  BORL-MM    PIC 99.
               10  BORL-DD    PIC 99.
           05  BORL-CREATED-TS            PIC X(26).
           05  BORL-SURVEYOR-REF          PIC X(12).
           05  BORL-VOYAGE-REF            PIC X(16).
           05  BORL-CREATED-BY            PIC X(12).
           05  BORL-PERIL-CODE            PIC X(4).
           05  BORL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORL-CARGO-CLASS           PIC X(4).
           05  BORL-LIEN-FLAG             PIC X.
           05  BORL-FILLER          PIC X(37).
