      * ==================================================================
      * COPYBOOK : PREF05ST - APAC1FLEET PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREF05ST.
           05  PREF-REC-TYPE        PIC X(2).
           05  PREF-PREMIUM-NO            PIC X(12).
           05  PREF-FLEET-REF             PIC X(16).
           05  PREF-COUNTRY-CODE          PIC X(2).
           05  PREF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREF-REMARKS               PIC X(120).
           05  PREF-APPROVED-FLAG         PIC X.
           05  PREF-INSURED-NAME          PIC X(60).
           05  PREF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREF-FILLER          PIC X(21).
