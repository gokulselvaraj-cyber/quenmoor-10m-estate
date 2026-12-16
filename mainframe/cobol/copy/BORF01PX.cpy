      * ==================================================================
      * COPYBOOK : BORF01PX - AMER FLEET BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORF01PX.
           05  BORF-REC-TYPE        PIC X(2).
           05  BORF-BORDEREAU-NO          PIC X(12).
           05  BORF-FLEET-REF             PIC X(12).
           05  BORF-VESSEL-NAME           PIC X(40).
           05  BORF-CARGO-CLASS           PIC X(4).
           05  BORF-PRIORITY              PIC S9(9) COMP.
           05  BORF-COUNTRY-CODE          PIC X(2).
           05  BORF-CONTACT-EMAIL         PIC X(80).
           05  BORF-CREATED-BY            PIC X(12).
           05  BORF-APPROVED-FLAG         PIC X.
           05  BORF-FILLER          PIC X(37).
