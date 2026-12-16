      * ==================================================================
      * COPYBOOK : EXPH02FX - NORDIC HULL EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPH02FX.
           05  EXPH-REC-TYPE        PIC X(2).
           05  EXPH-EXPOSURE-NO           PIC X(12).
           05  EXPH-HULL-REF              PIC X(16).
           05  EXPH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPH-COUNTRY-CODE          PIC X(2).
           05  EXPH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPH-APPROVED-FLAG         PIC X.
           05  EXPH-LIEN-FLAG             PIC X.
           05  EXPH-QUANTITY              PIC S9(9) COMP.
           05  EXPH-CONTACT-EMAIL         PIC X(80).
           05  EXPH-LINE-COUNT            PIC S9(9) COMP.
           05  EXPH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPH-BROKER-REF            PIC X(14).
           05  EXPH-FILLER          PIC X(37).
