      * ==================================================================
      * COPYBOOK : HOLH018B - APAC HULL HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLH018B.
           05  HOLH-REC-TYPE        PIC X(2).
           05  HOLH-HOLD-NO               PIC X(12).
           05  HOLH-HULL-REF              PIC X(12).
           05  HOLH-VOYAGE-REF            PIC X(16).
           05  HOLH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLH-LIEN-FLAG             PIC X.
           05  HOLH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLH-TREATY-REF            PIC X(12).
           05  HOLH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLH-PORT-OF-LOADING       PIC X(5).
           05  HOLH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLH-COUNTRY-CODE          PIC X(2).
           05  HOLH-SURVEYOR-REF          PIC X(12).
           05  HOLH-FILLER          PIC X(27).
