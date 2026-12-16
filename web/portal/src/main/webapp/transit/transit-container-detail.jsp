<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-container-detail: transit container after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Container" />
</jsp:include>
<div class="qnm-page qnm-transit-container">
  <h1>Transit Container</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Container no</th>
      <th>Transit ref</th>
      <th>Net amount</th>
      <th>Contact email</th>
      <th>Lien flag</th>
      <th>Vessel name</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitContainerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.containerNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${transitContainer.vesselName == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitContainer.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitContainer.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${transitContainer.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-container.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitContainer.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-container.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${transitContainer.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-container.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitContainer.taxAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitContainer.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(transitContainer.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${transitContainer.containerNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitContainer.containerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitContainer.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-container.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(transitContainer.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(transitContainer.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${transitContainer.vesselName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitContainer.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitContainer.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-container.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${transitContainer.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-container.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(transitContainer.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${transitContainer.cargoClass == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitContainer.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitContainer.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-container.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${transitContainer.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-container.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitContainer.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitContainer.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitContainer.cargoClass == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitContainer.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitContainer.sumInsured == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitContainer.sumInsured}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
