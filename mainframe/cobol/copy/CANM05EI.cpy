      * ==================================================================
      * COPYBOOK : CANM05EI - EMEA1MARINE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANM05EI.
           05  CANM-REC-TYPE        PIC X(2).
           05  CANM-CANCELLATION-NO       PIC X(12).
           05  CANM-MARINE-REF            PIC X(16).
           05  CANM-LIEN-FLAG             PIC X.
           05  CANM-TREATY-REF            PIC X(12).
           05  CANM-SURVEYOR-REF          PIC X(12).
           05  CANM-BROKER-REF            PIC X(14).
           05  CANM-CANCELLED-FLAG        PIC X.
           05  CANM-STATUS-CODE           PIC X(3).
           05  CANM-CARGO-CLASS           PIC X(4).
           05  CANM-CREATED-TS            PIC X(26).
           05  CANM-VOYAGE-REF            PIC X(16).
           05  CANM-FILLER          PIC X(34).
