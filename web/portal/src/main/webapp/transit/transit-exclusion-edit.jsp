<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-exclusion-edit: transit exclusion for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Exclusion" />
</jsp:include>
<div class="qnm-page qnm-transit-exclusion">
  <h1>Transit Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Transit ref</th>
      <th>Status code</th>
      <th>Quantity</th>
      <th>Deductible amount</th>
      <th>Created by</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${transitExclusion.createdBy == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExclusion.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitExclusion.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exclusion.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitExclusion.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-exclusion.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(transitExclusion.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${transitExclusion.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exclusion.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitExclusion.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-exclusion.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitExclusion.netAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExclusion.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitExclusion.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExclusion.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitExclusion.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exclusion.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitExclusion.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exclusion.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitExclusion.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exclusion.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitExclusion.settlementDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExclusion.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitExclusion.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exclusion.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${transitExclusion.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-exclusion.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(transitExclusion.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${transitExclusion.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-exclusion.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(transitExclusion.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
