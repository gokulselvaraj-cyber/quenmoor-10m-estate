<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-slip-search: liability slip before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Slip" />
</jsp:include>
<div class="qnm-page qnm-liability-slip">
  <h1>Liability Slip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Slip no</th>
      <th>Liability ref</th>
      <th>Reserve amount</th>
      <th>Expiry date</th>
      <th>Rate pct</th>
      <th>Approved flag</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilitySlipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.slipNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(liabilitySlip.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(liabilitySlip.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(liabilitySlip.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilitySlip.effectiveDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilitySlip.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-slip.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilitySlip.ratePct == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilitySlip.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilitySlip.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-slip.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilitySlip.slipNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.slipNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(liabilitySlip.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${liabilitySlip.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-slip.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilitySlip.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-slip.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(liabilitySlip.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${liabilitySlip.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-slip.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${liabilitySlip.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-slip.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${liabilitySlip.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-slip.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(liabilitySlip.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilitySlip.liabilityRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilitySlip.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-slip.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(liabilitySlip.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${liabilitySlip.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-slip.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilitySlip.lienFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilitySlip.lienFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilitySlip.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-slip.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilitySlip.lienFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilitySlip.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-slip.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilitySlip.lienFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilitySlip.ratePct == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilitySlip.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-slip.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(liabilitySlip.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${liabilitySlip.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-slip.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilitySlip.lienFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.lienFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
