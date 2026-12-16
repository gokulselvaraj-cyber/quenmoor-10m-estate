      * ==================================================================
      * COPYBOOK : AUDC01BW - APAC CARGO AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDC01BW.
           05  AUDC-REC-TYPE        PIC X(2).
           05  AUDC-AUDIT-NO              PIC X(12).
           05  AUDC-CARGO-REF             PIC X(16).
           05  AUDC-BROKER-REF            PIC X(14).
           05  AUDC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDC-QUANTITY              PIC S9(9) COMP.
           05  AUDC-LIEN-FLAG             PIC X.
           05  AUDC-TREATY-REF            PIC X(12).
           05  AUDC-EFFECTIVE-DATE        PIC 9(8).
           05  AUDC-EFFECTIVE-DATE-R REDEFINES AUDC-EFFECTIVE-DATE.
               10  AUDC-YYYY  PIC 9(4).
               10  AUDC-MM    PIC 99.
               10  AUDC-DD    PIC 99.
           05  AUDC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDC-CANCELLED-FLAG        PIC X.
           05  AUDC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDC-FILLER          PIC X(36).
