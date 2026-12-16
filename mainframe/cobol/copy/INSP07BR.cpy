      * ==================================================================
      * COPYBOOK : INSP07BR - IBERIA1PROJECT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP07BR.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSURED-NO            PIC X(12).
           05  INSP-PROJECT-REF           PIC X(10).
           05  INSP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSP-APPROVED-FLAG         PIC X.
           05  INSP-STATUS-CODE           PIC X(3).
           05  INSP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-EFFECTIVE-DATE        PIC 9(8).
           05  INSP-EFFECTIVE-DATE-R REDEFINES INSP-EFFECTIVE-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-TREATY-REF            PIC X(12).
           05  INSP-CREATED-BY            PIC X(12).
           05  INSP-VESSEL-NAME           PIC X(40).
           05  INSP-CONTACT-EMAIL         PIC X(80).
           05  INSP-INSURED-NAME          PIC X(60).
           05  INSP-PORT-OF-LOADING       PIC X(5).
           05  INSP-FILLER          PIC X(31).
