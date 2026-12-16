      * ==================================================================
      * COPYBOOK : SURT01TG - AMER TRANSIT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURT01TG.
           05  SURT-REC-TYPE        PIC X(2).
           05  SURT-SURVEYOR-NO           PIC X(12).
           05  SURT-TRANSIT-REF           PIC X(16).
           05  SURT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURT-COUNTRY-CODE          PIC X(2).
           05  SURT-VOYAGE-REF            PIC X(16).
           05  SURT-EFFECTIVE-DATE        PIC 9(8).
           05  SURT-EFFECTIVE-DATE-R REDEFINES SURT-EFFECTIVE-DATE.
               10  SURT-YYYY  PIC 9(4).
               10  SURT-MM    PIC 99.
               10  SURT-DD    PIC 99.
           05  SURT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURT-STATUS-CODE           PIC X(3).
           05  SURT-LIEN-FLAG             PIC X.
           05  SURT-CONTACT-EMAIL         PIC X(80).
           05  SURT-FILLER          PIC X(20).
