      * ==================================================================
      * COPYBOOK : EXCF060D - APAC1FLEET EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF060D.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCLUSION-NO          PIC X(12).
           05  EXCF-FLEET-REF             PIC X(12).
           05  EXCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCF-CURRENCY-CODE         PIC X(3).
           05  EXCF-COUNTRY-CODE          PIC X(2).
           05  EXCF-REMARKS               PIC X(120).
           05  EXCF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCF-TREATY-REF            PIC X(12).
           05  EXCF-PORT-OF-LOADING       PIC X(5).
           05  EXCF-SURVEYOR-REF          PIC X(12).
           05  EXCF-FILLER          PIC X(29).
