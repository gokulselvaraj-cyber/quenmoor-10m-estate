<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-ledger-summary: liability ledger for the quarter-end accrual --%>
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
    <c:when test="${liabilityLedger.createdTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityLedger.ledgerNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityLedger.countryCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(liabilityLedger.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(liabilityLedger.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityLedger.countryCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityLedger.ledgerNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-ledger.ledger-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
