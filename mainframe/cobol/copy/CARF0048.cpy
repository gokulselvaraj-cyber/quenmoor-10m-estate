      * ==================================================================
      * COPYBOOK : CARF0048 - FLEET CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARF0048.
           05  CARF-REC-TYPE        PIC X(2).
           05  CARF-CARRIER-NO            PIC X(12).
           05  CARF-FLEET-REF             PIC X(10).
           05  CARF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARF-CONTACT-EMAIL         PIC X(80).
           05  CARF-CANCELLED-FLAG        PIC X.
           05  CARF-INSURED-NAME          PIC X(60).
           05  CARF-APPROVED-FLAG         PIC X.
           05  CARF-LIEN-FLAG             PIC X.
           05  CARF-QUANTITY              PIC S9(9) COMP.
           05  CARF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARF-PERIL-CODE            PIC X(4).
           05  CARF-BROKER-REF            PIC X(14).
           05  CARF-FILLER          PIC X(24).
