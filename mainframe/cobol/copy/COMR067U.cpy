      * ==================================================================
      * COPYBOOK : COMR067U - AMER1REINSURANCE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMR067U.
           05  COMR-REC-TYPE        PIC X(2).
           05  COMR-COMMISSION-NO         PIC X(12).
           05  COMR-REINSURANCE-REF       PIC X(16).
           05  COMR-SETTLEMENT-DATE       PIC 9(8).
           05  COMR-SETTLEMENT-DATE-R REDEFINES COMR-SETTLEMENT-DATE.
               10  COMR-YYYY  PIC 9(4).
               10  COMR-MM    PIC 99.
               10  COMR-DD    PIC 99.
           05  COMR-REMARKS               PIC X(120).
           05  COMR-LINE-COUNT            PIC S9(9) COMP.
           05  COMR-COUNTRY-CODE          PIC X(2).
           05  COMR-APPROVED-FLAG         PIC X.
           05  COMR-LIEN-FLAG             PIC X.
           05  COMR-PRIORITY              PIC S9(9) COMP.
           05  COMR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMR-STATUS-CODE           PIC X(3).
           05  COMR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMR-PORT-OF-LOADING       PIC X(5).
           05  COMR-BROKER-REF            PIC X(14).
           05  COMR-FILLER          PIC X(34).
