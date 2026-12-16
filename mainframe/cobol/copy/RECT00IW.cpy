      * ==================================================================
      * COPYBOOK : RECT00IW - TRANSIT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT00IW.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECOVERY-NO           PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(16).
           05  RECT-INSURED-NAME          PIC X(60).
           05  RECT-BROKER-REF            PIC X(14).
           05  RECT-CREATED-BY            PIC X(12).
           05  RECT-COUNTRY-CODE          PIC X(2).
           05  RECT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECT-LINE-COUNT            PIC S9(9) COMP.
           05  RECT-QUANTITY              PIC S9(9) COMP.
           05  RECT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECT-CONTACT-EMAIL         PIC X(80).
           05  RECT-SURVEYOR-REF          PIC X(12).
           05  RECT-FILLER          PIC X(24).
