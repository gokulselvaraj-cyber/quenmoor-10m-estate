<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-container-summary: transit container ahead of the audit cut-off --%>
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
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(transitContainer.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${transitContainer.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-container.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${transitContainer.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-container.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitContainer.netAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitContainer.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(transitContainer.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(transitContainer.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${transitContainer.containerNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-container.container-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitContainer.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-container.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitContainer.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-container.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerNo">Container no</label>
    <input type="text" id="containerNo" name="containerNo" value="${fn:escapeXml(transitContainer.containerNo)}" />
    <span class="hint"><fmt:message key="hint.container-no" /></span>
  </div>
  <c:if test="${transitContainer.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-container.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(transitContainer.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitContainer.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${transitContainer.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-container.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitContainer.sumInsured == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitContainer.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitContainer.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-container.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${transitContainer.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-container.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${transitContainer.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-container.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitContainer.containerNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-container.container-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitContainer.transitRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitContainer.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitContainer.lienFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitContainer.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(transitContainer.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
