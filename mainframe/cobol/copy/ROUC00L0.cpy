      * ==================================================================
      * COPYBOOK : ROUC00L0 - EMEA CARGO ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUC00L0.
           05  ROUC-REC-TYPE        PIC X(2).
           05  ROUC-ROUTE-NO              PIC X(12).
           05  ROUC-CARGO-REF             PIC X(12).
           05  ROUC-EFFECTIVE-DATE        PIC 9(8).
           05  ROUC-EFFECTIVE-DATE-R REDEFINES ROUC-EFFECTIVE-DATE.
               10  ROUC-YYYY  PIC 9(4).
               10  ROUC-MM    PIC 99.
               10  ROUC-DD    PIC 99.
           05  ROUC-APPROVED-FLAG         PIC X.
           05  ROUC-VESSEL-NAME           PIC X(40).
           05  ROUC-LINE-COUNT            PIC S9(9) COMP.
           05  ROUC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUC-LIEN-FLAG             PIC X.
           05  ROUC-BROKER-REF            PIC X(14).
           05  ROUC-STATUS-CODE           PIC X(3).
           05  ROUC-PRIORITY              PIC S9(9) COMP.
           05  ROUC-CREATED-BY            PIC X(12).
           05  ROUC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUC-FILLER          PIC X(28).
