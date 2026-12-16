      * ==================================================================
      * COPYBOOK : CARF06S8 - NORDIC1FLEET CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARF06S8.
           05  CARF-REC-TYPE        PIC X(2).
           05  CARF-CARRIER-NO            PIC X(12).
           05  CARF-FLEET-REF             PIC X(10).
           05  CARF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARF-INSURED-NAME          PIC X(60).
           05  CARF-LIEN-FLAG             PIC X.
           05  CARF-SURVEYOR-REF          PIC X(12).
           05  CARF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARF-UPDATED-TS            PIC X(26).
           05  CARF-CONTACT-EMAIL         PIC X(80).
           05  CARF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARF-PORT-OF-LOADING       PIC X(5).
           05  CARF-PRIORITY              PIC S9(9) COMP.
           05  CARF-CARGO-CLASS           PIC X(4).
           05  CARF-FILLER          PIC X(24).
