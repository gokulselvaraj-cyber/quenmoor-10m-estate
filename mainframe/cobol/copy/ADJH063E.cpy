      * ==================================================================
      * COPYBOOK : ADJH063E - APAC1HULL ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJH063E.
           05  ADJH-REC-TYPE        PIC X(2).
           05  ADJH-ADJUSTER-NO           PIC X(12).
           05  ADJH-HULL-REF              PIC X(12).
           05  ADJH-REMARKS               PIC X(120).
           05  ADJH-SURVEYOR-REF          PIC X(12).
           05  ADJH-VOYAGE-REF            PIC X(16).
           05  ADJH-INSURED-NAME          PIC X(60).
           05  ADJH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJH-TREATY-REF            PIC X(12).
           05  ADJH-PERIL-CODE            PIC X(4).
           05  ADJH-CURRENCY-CODE         PIC X(3).
           05  ADJH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJH-COUNTRY-CODE          PIC X(2).
           05  ADJH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJH-FILLER          PIC X(18).
