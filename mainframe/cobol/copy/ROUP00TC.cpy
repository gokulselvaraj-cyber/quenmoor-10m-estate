      * ==================================================================
      * COPYBOOK : ROUP00TC - EMEA PROJECT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUP00TC.
           05  ROUP-REC-TYPE        PIC X(2).
           05  ROUP-ROUTE-NO              PIC X(12).
           05  ROUP-PROJECT-REF           PIC X(16).
           05  ROUP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUP-CARGO-CLASS           PIC X(4).
           05  ROUP-EFFECTIVE-DATE        PIC 9(8).
           05  ROUP-EFFECTIVE-DATE-R REDEFINES ROUP-EFFECTIVE-DATE.
               10  ROUP-YYYY  PIC 9(4).
               10  ROUP-MM    PIC 99.
               10  ROUP-DD    PIC 99.
           05  ROUP-CONTACT-EMAIL         PIC X(80).
           05  ROUP-PORT-OF-LOADING       PIC X(5).
           05  ROUP-PERIL-CODE            PIC X(4).
           05  ROUP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUP-LIEN-FLAG             PIC X.
           05  ROUP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUP-INSURED-NAME          PIC X(60).
           05  ROUP-PRIORITY              PIC S9(9) COMP.
           05  ROUP-FILLER          PIC X(16).
