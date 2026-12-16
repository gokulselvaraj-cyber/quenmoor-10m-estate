      * ==================================================================
      * COPYBOOK : ADJL057Q - EMEA1LIABILITY ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJL057Q.
           05  ADJL-REC-TYPE        PIC X(2).
           05  ADJL-ADJUSTER-NO           PIC X(12).
           05  ADJL-LIABILITY-REF         PIC X(10).
           05  ADJL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJL-EFFECTIVE-DATE        PIC 9(8).
           05  ADJL-EFFECTIVE-DATE-R REDEFINES ADJL-EFFECTIVE-DATE.
               10  ADJL-YYYY  PIC 9(4).
               10  ADJL-MM    PIC 99.
               10  ADJL-DD    PIC 99.
           05  ADJL-TREATY-REF            PIC X(12).
           05  ADJL-PERIL-CODE            PIC X(4).
           05  ADJL-INSURED-NAME          PIC X(60).
           05  ADJL-VESSEL-NAME           PIC X(40).
           05  ADJL-CONTACT-EMAIL         PIC X(80).
           05  ADJL-REMARKS               PIC X(120).
           05  ADJL-QUANTITY              PIC S9(9) COMP.
           05  ADJL-PORT-OF-LOADING       PIC X(5).
           05  ADJL-BROKER-REF            PIC X(14).
           05  ADJL-FILLER          PIC X(30).
