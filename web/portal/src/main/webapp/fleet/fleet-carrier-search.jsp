<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-carrier-search: fleet carrier for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Carrier" />
</jsp:include>
<div class="qnm-page qnm-fleet-carrier">
  <h1>Fleet Carrier</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Carrier no</th>
      <th>Fleet ref</th>
      <th>Sum insured</th>
      <th>Contact email</th>
      <th>Cancelled flag</th>
      <th>Insured name</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetCarrierList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.carrierNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetCarrier.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-carrier.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCarrier.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-carrier.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCarrier.fleetRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCarrier.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCarrier.carrierNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-carrier.carrier-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCarrier.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-carrier.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCarrier.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-carrier.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCarrier.insuredName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCarrier.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(fleetCarrier.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetCarrier.insuredName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCarrier.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetCarrier.quantity == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCarrier.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCarrier.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-carrier.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCarrier.fleetRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCarrier.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(fleetCarrier.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetCarrier.contactEmail == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCarrier.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
