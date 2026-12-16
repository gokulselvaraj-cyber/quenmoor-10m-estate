      * ==================================================================
      * COPYBOOK : WARH004N - HULL WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARH004N.
           05  WARH-REC-TYPE        PIC X(2).
           05  WARH-WARRANTY-NO           PIC X(12).
           05  WARH-HULL-REF              PIC X(16).
           05  WARH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARH-STATUS-CODE           PIC X(3).
           05  WARH-PRIORITY              PIC S9(9) COMP.
           05  WARH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARH-INSURED-NAME          PIC X(60).
           05  WARH-VESSEL-NAME           PIC X(40).
           05  WARH-REMARKS               PIC X(120).
           05  WARH-CONTACT-EMAIL         PIC X(80).
           05  WARH-FILLER          PIC X(39).
