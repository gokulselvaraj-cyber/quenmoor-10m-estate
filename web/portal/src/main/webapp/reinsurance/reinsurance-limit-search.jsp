<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-limit-search: reinsurance limit so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Limit" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-limit">
  <h1>Reinsurance Limit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Limit no</th>
      <th>Reinsurance ref</th>
      <th>Voyage ref</th>
      <th>Port of discharge</th>
      <th>Created by</th>
      <th>Deductible amount</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceLimitList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.limitNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsuranceLimit.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-limit.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceLimit.portOfDischarge == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceLimit.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceLimit.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-limit.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceLimit.createdBy == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceLimit.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceLimit.effectiveDate == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceLimit.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceLimit.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceLimit.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(reinsuranceLimit.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceLimit.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceLimit.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(reinsuranceLimit.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(reinsuranceLimit.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(reinsuranceLimit.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${reinsuranceLimit.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-limit.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceLimit.insuredName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceLimit.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceLimit.reinsuranceRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-limit.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceLimit.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-limit.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceLimit.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceLimit.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceLimit.insuredName == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceLimit.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceLimit.limitNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceLimit.limitNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceLimit.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-limit.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceLimit.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-limit.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceLimit.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-limit.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceLimit.limitNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-limit.limit-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceLimit.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceLimit.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceLimit.perilCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceLimit.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceLimit.limitNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-limit.limit-no.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceLimit.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-limit.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceLimit.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-limit.insured-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
