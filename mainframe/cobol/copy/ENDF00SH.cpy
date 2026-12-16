      * ==================================================================
      * COPYBOOK : ENDF00SH - EMEA FLEET ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDF00SH.
           05  ENDF-REC-TYPE        PIC X(2).
           05  ENDF-ENDORSEMENT-NO        PIC X(12).
           05  ENDF-FLEET-REF             PIC X(16).
           05  ENDF-PRIORITY              PIC S9(9) COMP.
           05  ENDF-CREATED-TS            PIC X(26).
           05  ENDF-EFFECTIVE-DATE        PIC 9(8).
           05  ENDF-EFFECTIVE-DATE-R REDEFINES ENDF-EFFECTIVE-DATE.
               10  ENDF-YYYY  PIC 9(4).
               10  ENDF-MM    PIC 99.
               10  ENDF-DD    PIC 99.
           05  ENDF-VESSEL-NAME           PIC X(40).
           05  ENDF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDF-TREATY-REF            PIC X(12).
           05  ENDF-CONTACT-EMAIL         PIC X(80).
           05  ENDF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDF-BROKER-REF            PIC X(14).
           05  ENDF-FILLER          PIC X(33).
