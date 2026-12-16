      * ==================================================================
      * COPYBOOK : RECT02QW - NORDIC TRANSIT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT02QW.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECOVERY-NO           PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(16).
           05  RECT-CONTACT-EMAIL         PIC X(80).
           05  RECT-SURVEYOR-REF          PIC X(12).
           05  RECT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECT-BROKER-REF            PIC X(14).
           05  RECT-VESSEL-NAME           PIC X(40).
           05  RECT-COUNTRY-CODE          PIC X(2).
           05  RECT-FILLER          PIC X(24).
