      * ==================================================================
      * COPYBOOK : SALF04I9 - LEVANT FLEET SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALF04I9.
           05  SALF-REC-TYPE        PIC X(2).
           05  SALF-SALVAGE-NO            PIC X(12).
           05  SALF-FLEET-REF             PIC X(16).
           05  SALF-CARGO-CLASS           PIC X(4).
           05  SALF-PRIORITY              PIC S9(9) COMP.
           05  SALF-CREATED-BY            PIC X(12).
           05  SALF-PORT-OF-DISCHARGE     PIC X(5).
           05  SALF-STATUS-CODE           PIC X(3).
           05  SALF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALF-SURVEYOR-REF          PIC X(12).
           05  SALF-FILLER          PIC X(25).
