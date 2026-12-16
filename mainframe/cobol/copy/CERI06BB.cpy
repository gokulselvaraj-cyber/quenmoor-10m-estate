      * ==================================================================
      * COPYBOOK : CERI06BB - AMER1INLAND CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERI06BB.
           05  CERI-REC-TYPE        PIC X(2).
           05  CERI-CERTIFICATE-NO        PIC X(12).
           05  CERI-INLAND-REF            PIC X(16).
           05  CERI-INSURED-NAME          PIC X(60).
           05  CERI-SURVEYOR-REF          PIC X(12).
           05  CERI-PRIORITY              PIC S9(9) COMP.
           05  CERI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERI-CANCELLED-FLAG        PIC X.
           05  CERI-PERIL-CODE            PIC X(4).
           05  CERI-CREATED-BY            PIC X(12).
           05  CERI-FILLER          PIC X(39).
