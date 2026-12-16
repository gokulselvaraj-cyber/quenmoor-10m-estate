      * ==================================================================
      * COPYBOOK : DEPH06VL - NORDIC1HULL DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPH06VL.
           05  DEPH-REC-TYPE        PIC X(2).
           05  DEPH-DEPOT-NO              PIC X(12).
           05  DEPH-HULL-REF              PIC X(10).
           05  DEPH-PRIORITY              PIC S9(9) COMP.
           05  DEPH-BROKER-REF            PIC X(14).
           05  DEPH-CREATED-TS            PIC X(26).
           05  DEPH-PORT-OF-LOADING       PIC X(5).
           05  DEPH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPH-VESSEL-NAME           PIC X(40).
           05  DEPH-SURVEYOR-REF          PIC X(12).
           05  DEPH-FILLER          PIC X(25).
