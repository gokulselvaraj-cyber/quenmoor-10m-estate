<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-container-edit: reinsurance container before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Container" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-container">
  <h1>Reinsurance Container</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Container no</th>
      <th>Reinsurance ref</th>
      <th>Effective date</th>
      <th>Gross amount</th>
      <th>Created ts</th>
      <th>Reserve amount</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceContainerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.containerNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsuranceContainer.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-container.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceContainer.reserveAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceContainer.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceContainer.settlementDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceContainer.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(reinsuranceContainer.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${reinsuranceContainer.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-container.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceContainer.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceContainer.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceContainer.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-container.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceContainer.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceContainer.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerNo">Container no</label>
    <input type="text" id="containerNo" name="containerNo" value="${fn:escapeXml(reinsuranceContainer.containerNo)}" />
    <span class="hint"><fmt:message key="hint.container-no" /></span>
  </div>
  <c:if test="${reinsuranceContainer.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-container.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceContainer.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-container.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceContainer.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceContainer.perilCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceContainer.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceContainer.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceContainer.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(reinsuranceContainer.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${reinsuranceContainer.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-container.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceContainer.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-container.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceContainer.grossAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceContainer.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceContainer.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-container.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceContainer.reinsuranceRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-container.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceContainer.deductibleAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceContainer.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceContainer.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
