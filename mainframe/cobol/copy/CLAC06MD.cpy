      * ==================================================================
      * COPYBOOK : CLAC06MD - AMER1CARGO CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC06MD.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAIM-NO              PIC X(12).
           05  CLAC-CARGO-REF             PIC X(10).
           05  CLAC-SURVEYOR-REF          PIC X(12).
           05  CLAC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAC-CURRENCY-CODE         PIC X(3).
           05  CLAC-CANCELLED-FLAG        PIC X.
           05  CLAC-PORT-OF-LOADING       PIC X(5).
           05  CLAC-CREATED-BY            PIC X(12).
           05  CLAC-CONTACT-EMAIL         PIC X(80).
           05  CLAC-FILLER          PIC X(29).
