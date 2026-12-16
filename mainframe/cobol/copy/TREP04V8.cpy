      * ==================================================================
      * COPYBOOK : TREP04V8 - LEVANT PROJECT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREP04V8.
           05  TREP-REC-TYPE        PIC X(2).
           05  TREP-TREATY-NO             PIC X(12).
           05  TREP-PROJECT-REF           PIC X(16).
           05  TREP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREP-APPROVED-FLAG         PIC X.
           05  TREP-VESSEL-NAME           PIC X(40).
           05  TREP-PORT-OF-LOADING       PIC X(5).
           05  TREP-SURVEYOR-REF          PIC X(12).
           05  TREP-BROKER-REF            PIC X(14).
           05  TREP-EXPIRY-DATE           PIC 9(8).
           05  TREP-EXPIRY-DATE-R REDEFINES TREP-EXPIRY-DATE.
               10  TREP-YYYY  PIC 9(4).
               10  TREP-MM    PIC 99.
               10  TREP-DD    PIC 99.
           05  TREP-LIEN-FLAG             PIC X.
           05  TREP-QUANTITY              PIC S9(9) COMP.
           05  TREP-CONTACT-EMAIL         PIC X(80).
           05  TREP-FILLER          PIC X(36).
