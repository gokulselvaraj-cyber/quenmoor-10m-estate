      * ==================================================================
      * COPYBOOK : INSO01HR - APAC OFFSHORE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO01HR.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSURED-NO            PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(12).
           05  INSO-APPROVED-FLAG         PIC X.
           05  INSO-LIEN-FLAG             PIC X.
           05  INSO-EFFECTIVE-DATE        PIC 9(8).
           05  INSO-EFFECTIVE-DATE-R REDEFINES INSO-EFFECTIVE-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-SURVEYOR-REF          PIC X(12).
           05  INSO-PORT-OF-LOADING       PIC X(5).
           05  INSO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSO-CONTACT-EMAIL         PIC X(80).
           05  INSO-FILLER          PIC X(31).
