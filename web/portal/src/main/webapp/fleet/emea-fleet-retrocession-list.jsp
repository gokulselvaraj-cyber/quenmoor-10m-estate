<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-fleet-retrocession-list: emea fleet retrocession for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Fleet Retrocession" />
</jsp:include>
<div class="qnm-page qnm-emea-fleet-retrocession">
  <h1>Emea Fleet Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Fleet ref</th>
      <th>Approved flag</th>
      <th>Reserve amount</th>
      <th>Port of loading</th>
      <th>Insured name</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaFleetRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(emeaFleetRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(emeaFleetRetrocession.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaFleetRetrocession.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${emeaFleetRetrocession.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-retrocession.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetRetrocession.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-retrocession.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaFleetRetrocession.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaFleetRetrocession.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${emeaFleetRetrocession.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-retrocession.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaFleetRetrocession.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaFleetRetrocession.retrocessionNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetRetrocession.retrocessionNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaFleetRetrocession.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${emeaFleetRetrocession.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-retrocession.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaFleetRetrocession.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaFleetRetrocession.cargoClass == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetRetrocession.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetRetrocession.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-retrocession.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetRetrocession.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-retrocession.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(emeaFleetRetrocession.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaFleetRetrocession.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${emeaFleetRetrocession.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-retrocession.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(emeaFleetRetrocession.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaFleetRetrocession.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${emeaFleetRetrocession.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetRetrocession.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-retrocession.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaFleetRetrocession.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${emeaFleetRetrocession.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetRetrocession.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-retrocession.fleet-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(emeaFleetRetrocession.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
