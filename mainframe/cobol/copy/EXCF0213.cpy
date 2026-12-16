      * ==================================================================
      * COPYBOOK : EXCF0213 - AMER FLEET EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF0213.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCESS-NO             PIC X(12).
           05  EXCF-FLEET-REF             PIC X(12).
           05  EXCF-INSURED-NAME          PIC X(60).
           05  EXCF-LIEN-FLAG             PIC X.
           05  EXCF-EFFECTIVE-DATE        PIC 9(8).
           05  EXCF-EFFECTIVE-DATE-R REDEFINES EXCF-EFFECTIVE-DATE.
               10  EXCF-YYYY  PIC 9(4).
               10  EXCF-MM    PIC 99.
               10  EXCF-DD    PIC 99.
           05  EXCF-SURVEYOR-REF          PIC X(12).
           05  EXCF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCF-UPDATED-TS            PIC X(26).
           05  EXCF-PRIORITY              PIC S9(9) COMP.
           05  EXCF-FILLER          PIC X(31).
