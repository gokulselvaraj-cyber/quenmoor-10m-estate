      * ==================================================================
      * COPYBOOK : INSF00W3 - EMEA FLEET INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF00W3.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSURED-NO            PIC X(12).
           05  INSF-FLEET-REF             PIC X(10).
           05  INSF-EFFECTIVE-DATE        PIC 9(8).
           05  INSF-EFFECTIVE-DATE-R REDEFINES INSF-EFFECTIVE-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-STATUS-CODE           PIC X(3).
           05  INSF-CREATED-TS            PIC X(26).
           05  INSF-APPROVED-FLAG         PIC X.
           05  INSF-PORT-OF-DISCHARGE     PIC X(5).
           05  INSF-VOYAGE-REF            PIC X(16).
           05  INSF-LINE-COUNT            PIC S9(9) COMP.
           05  INSF-CONTACT-EMAIL         PIC X(80).
           05  INSF-REMARKS               PIC X(120).
           05  INSF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSF-FILLER          PIC X(19).
