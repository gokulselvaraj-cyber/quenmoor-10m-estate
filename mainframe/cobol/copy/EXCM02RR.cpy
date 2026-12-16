      * ==================================================================
      * COPYBOOK : EXCM02RR - NORDIC MARINE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM02RR.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCESS-NO             PIC X(12).
           05  EXCM-MARINE-REF            PIC X(16).
           05  EXCM-SURVEYOR-REF          PIC X(12).
           05  EXCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCM-LIEN-FLAG             PIC X.
           05  EXCM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCM-CREATED-BY            PIC X(12).
           05  EXCM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCM-APPROVED-FLAG         PIC X.
           05  EXCM-INSURED-NAME          PIC X(60).
           05  EXCM-EFFECTIVE-DATE        PIC 9(8).
           05  EXCM-EFFECTIVE-DATE-R REDEFINES EXCM-EFFECTIVE-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCM-TREATY-REF            PIC X(12).
           05  EXCM-FILLER          PIC X(31).
