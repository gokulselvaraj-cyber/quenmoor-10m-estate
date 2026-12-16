      * ==================================================================
      * COPYBOOK : INSF04GM - LEVANT FLEET INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF04GM.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSPECTION-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(12).
           05  INSF-CARGO-CLASS           PIC X(4).
           05  INSF-CREATED-TS            PIC X(26).
           05  INSF-PORT-OF-LOADING       PIC X(5).
           05  INSF-LINE-COUNT            PIC S9(9) COMP.
           05  INSF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSF-SURVEYOR-REF          PIC X(12).
           05  INSF-UPDATED-TS            PIC X(26).
           05  INSF-APPROVED-FLAG         PIC X.
           05  INSF-STATUS-CODE           PIC X(3).
           05  INSF-FILLER          PIC X(38).
