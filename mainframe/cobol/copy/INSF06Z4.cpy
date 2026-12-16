      * ==================================================================
      * COPYBOOK : INSF06Z4 - NORDIC1FLEET INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF06Z4.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSTALMENT-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(10).
           05  INSF-SURVEYOR-REF          PIC X(12).
           05  INSF-COUNTRY-CODE          PIC X(2).
           05  INSF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSF-VESSEL-NAME           PIC X(40).
           05  INSF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSF-BROKER-REF            PIC X(14).
           05  INSF-INSURED-NAME          PIC X(60).
           05  INSF-STATUS-CODE           PIC X(3).
           05  INSF-CURRENCY-CODE         PIC X(3).
           05  INSF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSF-CONTACT-EMAIL         PIC X(80).
           05  INSF-FILLER          PIC X(32).
