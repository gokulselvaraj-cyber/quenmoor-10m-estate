<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-premium-search: transit premium before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Premium" />
</jsp:include>
<div class="qnm-page qnm-transit-premium">
  <h1>Transit Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Transit ref</th>
      <th>Country code</th>
      <th>Created by</th>
      <th>Sum insured</th>
      <th>Surveyor ref</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitPremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${transitPremium.premiumNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPremium.premiumNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPremium.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-premium.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${transitPremium.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-premium.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPremium.sumInsured == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPremium.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPremium.premiumNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-premium.premium-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitPremium.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${transitPremium.statusCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPremium.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitPremium.createdTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPremium.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitPremium.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${transitPremium.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-premium.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitPremium.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-premium.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPremium.transitRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPremium.transitRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
