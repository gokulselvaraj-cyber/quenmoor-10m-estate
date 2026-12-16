      * ==================================================================
      * COPYBOOK : DEPL06JX - AMER1LIABILITY DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPL06JX.
           05  DEPL-REC-TYPE        PIC X(2).
           05  DEPL-DEPOT-NO              PIC X(12).
           05  DEPL-LIABILITY-REF         PIC X(16).
           05  DEPL-INSURED-NAME          PIC X(60).
           05  DEPL-VESSEL-NAME           PIC X(40).
           05  DEPL-VOYAGE-REF            PIC X(16).
           05  DEPL-EFFECTIVE-DATE        PIC 9(8).
           05  DEPL-EFFECTIVE-DATE-R REDEFINES DEPL-EFFECTIVE-DATE.
               10  DEPL-YYYY  PIC 9(4).
               10  DEPL-MM    PIC 99.
               10  DEPL-DD    PIC 99.
           05  DEPL-LIEN-FLAG             PIC X.
           05  DEPL-TREATY-REF            PIC X(12).
           05  DEPL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPL-SURVEYOR-REF          PIC X(12).
           05  DEPL-FILLER          PIC X(37).
