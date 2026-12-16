      * ==================================================================
      * COPYBOOK : EXCF07L3 - IBERIA1FLEET EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF07L3.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCESS-NO             PIC X(12).
           05  EXCF-FLEET-REF             PIC X(12).
           05  EXCF-LINE-COUNT            PIC S9(9) COMP.
           05  EXCF-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCF-QUANTITY              PIC S9(9) COMP.
           05  EXCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCF-CREATED-TS            PIC X(26).
           05  EXCF-CONTACT-EMAIL         PIC X(80).
           05  EXCF-SURVEYOR-REF          PIC X(12).
           05  EXCF-FILLER          PIC X(31).
