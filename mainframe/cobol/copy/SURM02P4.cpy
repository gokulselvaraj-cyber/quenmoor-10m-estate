      * ==================================================================
      * COPYBOOK : SURM02P4 - NORDIC MARINE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURM02P4.
           05  SURM-REC-TYPE        PIC X(2).
           05  SURM-SURVEYOR-NO           PIC X(12).
           05  SURM-MARINE-REF            PIC X(12).
           05  SURM-EFFECTIVE-DATE        PIC 9(8).
           05  SURM-EFFECTIVE-DATE-R REDEFINES SURM-EFFECTIVE-DATE.
               10  SURM-YYYY  PIC 9(4).
               10  SURM-MM    PIC 99.
               10  SURM-DD    PIC 99.
           05  SURM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURM-APPROVED-FLAG         PIC X.
           05  SURM-COUNTRY-CODE          PIC X(2).
           05  SURM-BROKER-REF            PIC X(14).
           05  SURM-LIEN-FLAG             PIC X.
           05  SURM-LINE-COUNT            PIC S9(9) COMP.
           05  SURM-QUANTITY              PIC S9(9) COMP.
           05  SURM-INSURED-NAME          PIC X(60).
           05  SURM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURM-CONTACT-EMAIL         PIC X(80).
           05  SURM-FILLER          PIC X(32).
