<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-ledger-list: liability ledger once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Ledger" />
</jsp:include>
<div class="qnm-page qnm-liability-ledger">
  <h1>Liability Ledger</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Ledger no</th>
      <th>Liability ref</th>
      <th>Remarks</th>
      <th>Surveyor ref</th>
      <th>Expiry date</th>
      <th>Created ts</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityLedgerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.ledgerNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityLedger.expiryDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityLedger.treatyRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityLedger.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-ledger.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ledgerNo">Ledger no</label>
    <input type="text" id="ledgerNo" name="ledgerNo" value="${fn:escapeXml(liabilityLedger.ledgerNo)}" />
    <span class="hint"><fmt:message key="hint.ledger-no" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityLedger.remarks == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityLedger.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-ledger.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLedger.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-ledger.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityLedger.contactEmail == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityLedger.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-ledger.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(liabilityLedger.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityLedger.remarks == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityLedger.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityLedger.treatyRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(liabilityLedger.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(liabilityLedger.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityLedger.createdTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityLedger.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-ledger.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(liabilityLedger.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${liabilityLedger.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-ledger.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLedger.ledgerNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityLedger.countryCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(liabilityLedger.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityLedger.countryCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(liabilityLedger.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(liabilityLedger.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${liabilityLedger.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-ledger.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLedger.ledgerNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLedger.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-ledger.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityLedger.liabilityRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityLedger.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityLedger.cargoClass == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityLedger.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-ledger.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityLedger.expiryDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityLedger.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-ledger.country-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
