      * ==================================================================
      * COPYBOOK : ADJI016Q - APAC INLAND ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJI016Q.
           05  ADJI-REC-TYPE        PIC X(2).
           05  ADJI-ADJUSTER-NO           PIC X(12).
           05  ADJI-INLAND-REF            PIC X(12).
           05  ADJI-CONTACT-EMAIL         PIC X(80).
           05  ADJI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJI-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJI-INSURED-NAME          PIC X(60).
           05  ADJI-CANCELLED-FLAG        PIC X.
           05  ADJI-PORT-OF-LOADING       PIC X(5).
           05  ADJI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJI-EFFECTIVE-DATE        PIC 9(8).
           05  ADJI-EFFECTIVE-DATE-R REDEFINES ADJI-EFFECTIVE-DATE.
               10  ADJI-YYYY  PIC 9(4).
               10  ADJI-MM    PIC 99.
               10  ADJI-DD    PIC 99.
           05  ADJI-FILLER          PIC X(18).
