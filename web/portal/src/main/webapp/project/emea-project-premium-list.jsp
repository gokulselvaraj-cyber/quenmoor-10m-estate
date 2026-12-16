<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-project-premium-list: emea project premium once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Project Premium" />
</jsp:include>
<div class="qnm-page qnm-emea-project-premium">
  <h1>Emea Project Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Project ref</th>
      <th>Settlement date</th>
      <th>Country code</th>
      <th>Expiry date</th>
      <th>Voyage ref</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaProjectPremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaProjectPremium.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-premium.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectPremium.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-premium.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectPremium.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-premium.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectPremium.sumInsured == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectPremium.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaProjectPremium.voyageRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectPremium.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaProjectPremium.sumInsured == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectPremium.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectPremium.premiumNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-premium.premium-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectPremium.premiumNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-premium.premium-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectPremium.voyageRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectPremium.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectPremium.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-premium.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectPremium.settlementDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectPremium.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaProjectPremium.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="premiumNo">Premium no</label>
    <input type="text" id="premiumNo" name="premiumNo" value="${fn:escapeXml(emeaProjectPremium.premiumNo)}" />
    <span class="hint"><fmt:message key="hint.premium-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectPremium.priority == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectPremium.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaProjectPremium.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${emeaProjectPremium.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-premium.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectPremium.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-premium.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(emeaProjectPremium.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${emeaProjectPremium.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-premium.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaProjectPremium.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaProjectPremium.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectPremium.priority == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectPremium.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaProjectPremium.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaProjectPremium.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectPremium.voyageRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectPremium.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectPremium.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-premium.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(emeaProjectPremium.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${emeaProjectPremium.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-premium.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaProjectPremium.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectPremium.ratePct == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectPremium.ratePct}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
