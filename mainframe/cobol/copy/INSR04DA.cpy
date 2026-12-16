      * ==================================================================
      * COPYBOOK : INSR04DA - BALTIC REINSURANCE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR04DA.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSPECTION-NO         PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(16).
           05  INSR-REMARKS               PIC X(120).
           05  INSR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSR-EFFECTIVE-DATE        PIC 9(8).
           05  INSR-EFFECTIVE-DATE-R REDEFINES INSR-EFFECTIVE-DATE.
               10  INSR-YYYY  PIC 9(4).
               10  INSR-MM    PIC 99.
               10  INSR-DD    PIC 99.
           05  INSR-APPROVED-FLAG         PIC X.
           05  INSR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSR-PORT-OF-LOADING       PIC X(5).
           05  INSR-LIEN-FLAG             PIC X.
           05  INSR-CREATED-BY            PIC X(12).
           05  INSR-FILLER          PIC X(38).
