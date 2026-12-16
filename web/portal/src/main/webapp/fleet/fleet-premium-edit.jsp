<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-premium-edit: fleet premium after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Premium" />
</jsp:include>
<div class="qnm-page qnm-fleet-premium">
  <h1>Fleet Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Fleet ref</th>
      <th>Updated ts</th>
      <th>Remarks</th>
      <th>Treaty ref</th>
      <th>Peril code</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetPremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${fleetPremium.currencyCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPremium.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetPremium.perilCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPremium.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetPremium.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-premium.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetPremium.treatyRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPremium.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(fleetPremium.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${fleetPremium.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-premium.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPremium.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-premium.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPremium.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-premium.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(fleetPremium.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${fleetPremium.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-premium.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPremium.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-premium.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPremium.premiumNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-premium.premium-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPremium.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-premium.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetPremium.voyageRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPremium.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(fleetPremium.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetPremium.premiumNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPremium.premiumNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetPremium.premiumNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPremium.premiumNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
