<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-fleet-premium-list: emea fleet premium for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Fleet Premium" />
</jsp:include>
<div class="qnm-page qnm-emea-fleet-premium">
  <h1>Emea Fleet Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Fleet ref</th>
      <th>Lien flag</th>
      <th>Voyage ref</th>
      <th>Broker ref</th>
      <th>Contact email</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaFleetPremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaFleetPremium.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-premium.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetPremium.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-premium.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetPremium.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-premium.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetPremium.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-premium.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetPremium.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-premium.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetPremium.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-premium.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetPremium.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-premium.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetPremium.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-premium.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetPremium.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-premium.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaFleetPremium.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaFleetPremium.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaFleetPremium.fleetRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetPremium.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaFleetPremium.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaFleetPremium.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${emeaFleetPremium.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-premium.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaFleetPremium.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaFleetPremium.cargoClass == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetPremium.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaFleetPremium.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
