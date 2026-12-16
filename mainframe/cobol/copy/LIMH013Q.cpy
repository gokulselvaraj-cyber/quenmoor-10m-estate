      * ==================================================================
      * COPYBOOK : LIMH013Q - EMEA HULL LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMH013Q.
           05  LIMH-REC-TYPE        PIC X(2).
           05  LIMH-LIMIT-NO              PIC X(12).
           05  LIMH-HULL-REF              PIC X(12).
           05  LIMH-CANCELLED-FLAG        PIC X.
           05  LIMH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMH-CONTACT-EMAIL         PIC X(80).
           05  LIMH-INSURED-NAME          PIC X(60).
           05  LIMH-VOYAGE-REF            PIC X(16).
           05  LIMH-SURVEYOR-REF          PIC X(12).
           05  LIMH-REMARKS               PIC X(120).
           05  LIMH-FILLER          PIC X(30).
