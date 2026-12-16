      * ==================================================================
      * COPYBOOK : AUDH06XK - NORDIC1HULL AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDH06XK.
           05  AUDH-REC-TYPE        PIC X(2).
           05  AUDH-AUDIT-NO              PIC X(12).
           05  AUDH-HULL-REF              PIC X(12).
           05  AUDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDH-PRIORITY              PIC S9(9) COMP.
           05  AUDH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDH-REMARKS               PIC X(120).
           05  AUDH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDH-LINE-COUNT            PIC S9(9) COMP.
           05  AUDH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDH-STATUS-CODE           PIC X(3).
           05  AUDH-FILLER          PIC X(24).
