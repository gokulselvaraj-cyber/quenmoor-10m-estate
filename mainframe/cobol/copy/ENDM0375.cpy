      * ==================================================================
      * COPYBOOK : ENDM0375 - IBERIA MARINE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDM0375.
           05  ENDM-REC-TYPE        PIC X(2).
           05  ENDM-ENDORSEMENT-NO        PIC X(12).
           05  ENDM-MARINE-REF            PIC X(10).
           05  ENDM-STATUS-CODE           PIC X(3).
           05  ENDM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDM-CREATED-BY            PIC X(12).
           05  ENDM-INSURED-NAME          PIC X(60).
           05  ENDM-EFFECTIVE-DATE        PIC 9(8).
           05  ENDM-EFFECTIVE-DATE-R REDEFINES ENDM-EFFECTIVE-DATE.
               10  ENDM-YYYY  PIC 9(4).
               10  ENDM-MM    PIC 99.
               10  ENDM-DD    PIC 99.
           05  ENDM-CONTACT-EMAIL         PIC X(80).
           05  ENDM-VESSEL-NAME           PIC X(40).
           05  ENDM-FILLER          PIC X(33).
