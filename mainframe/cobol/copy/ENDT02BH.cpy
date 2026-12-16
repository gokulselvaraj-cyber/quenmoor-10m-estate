      * ==================================================================
      * COPYBOOK : ENDT02BH - NORDIC TRANSIT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDT02BH.
           05  ENDT-REC-TYPE        PIC X(2).
           05  ENDT-ENDORSEMENT-NO        PIC X(12).
           05  ENDT-TRANSIT-REF           PIC X(10).
           05  ENDT-VOYAGE-REF            PIC X(16).
           05  ENDT-COUNTRY-CODE          PIC X(2).
           05  ENDT-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDT-APPROVED-FLAG         PIC X.
           05  ENDT-SURVEYOR-REF          PIC X(12).
           05  ENDT-EFFECTIVE-DATE        PIC 9(8).
           05  ENDT-EFFECTIVE-DATE-R REDEFINES ENDT-EFFECTIVE-DATE.
               10  ENDT-YYYY  PIC 9(4).
               10  ENDT-MM    PIC 99.
               10  ENDT-DD    PIC 99.
           05  ENDT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDT-LIEN-FLAG             PIC X.
           05  ENDT-REMARKS               PIC X(120).
           05  ENDT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDT-FILLER          PIC X(21).
