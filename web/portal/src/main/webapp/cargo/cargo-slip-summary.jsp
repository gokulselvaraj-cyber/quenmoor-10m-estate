<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-slip-summary: cargo slip after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Slip" />
</jsp:include>
<div class="qnm-page qnm-cargo-slip">
  <h1>Cargo Slip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Slip no</th>
      <th>Cargo ref</th>
      <th>Country code</th>
      <th>Cancelled flag</th>
      <th>Insured name</th>
      <th>Contact email</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoSlipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.slipNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="slipNo">Slip no</label>
    <input type="text" id="slipNo" name="slipNo" value="${fn:escapeXml(cargoSlip.slipNo)}" />
    <span class="hint"><fmt:message key="hint.slip-no" /></span>
  </div>
  <c:if test="${cargoSlip.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-slip.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoSlip.slipNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoSlip.slipNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoSlip.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-slip.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoSlip.sumInsured == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoSlip.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoSlip.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-slip.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(cargoSlip.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${cargoSlip.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-slip.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoSlip.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
