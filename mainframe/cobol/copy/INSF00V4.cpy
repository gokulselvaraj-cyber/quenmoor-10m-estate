      * ==================================================================
      * COPYBOOK : INSF00V4 - EMEA FLEET INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF00V4.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSTALMENT-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(16).
           05  INSF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSF-COUNTRY-CODE          PIC X(2).
           05  INSF-REMARKS               PIC X(120).
           05  INSF-EFFECTIVE-DATE        PIC 9(8).
           05  INSF-EFFECTIVE-DATE-R REDEFINES INSF-EFFECTIVE-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-EXPIRY-DATE           PIC 9(8).
           05  INSF-EXPIRY-DATE-R REDEFINES INSF-EXPIRY-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-LIEN-FLAG             PIC X.
           05  INSF-QUANTITY              PIC S9(9) COMP.
           05  INSF-VOYAGE-REF            PIC X(16).
           05  INSF-TREATY-REF            PIC X(12).
           05  INSF-PRIORITY              PIC S9(9) COMP.
           05  INSF-FILLER          PIC X(32).
