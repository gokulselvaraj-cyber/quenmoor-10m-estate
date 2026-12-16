      * ==================================================================
      * COPYBOOK : INSF0703 - NORDIC1FLEET INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF0703.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSURED-NO            PIC X(12).
           05  INSF-FLEET-REF             PIC X(12).
           05  INSF-LIEN-FLAG             PIC X.
           05  INSF-BROKER-REF            PIC X(14).
           05  INSF-LINE-COUNT            PIC S9(9) COMP.
           05  INSF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSF-CREATED-BY            PIC X(12).
           05  INSF-COUNTRY-CODE          PIC X(2).
           05  INSF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSF-APPROVED-FLAG         PIC X.
           05  INSF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSF-SURVEYOR-REF          PIC X(12).
           05  INSF-PORT-OF-DISCHARGE     PIC X(5).
           05  INSF-EFFECTIVE-DATE        PIC 9(8).
           05  INSF-EFFECTIVE-DATE-R REDEFINES INSF-EFFECTIVE-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-FILLER          PIC X(19).
