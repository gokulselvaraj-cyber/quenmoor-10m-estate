<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-tariff-list: broker tariff for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Tariff" />
</jsp:include>
<div class="qnm-page qnm-broker-tariff">
  <h1>Broker Tariff</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Tariff no</th>
      <th>Broker ref</th>
      <th>Reserve amount</th>
      <th>Quantity</th>
      <th>Contact email</th>
      <th>Container count</th>
      <th>Port of discharge</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerTariffList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.tariffNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerTariff.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-tariff.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerTariff.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-tariff.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(brokerTariff.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${brokerTariff.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-tariff.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${brokerTariff.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-tariff.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${brokerTariff.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-tariff.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerTariff.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-tariff.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerTariff.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-tariff.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerTariff.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-tariff.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerTariff.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-tariff.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${brokerTariff.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-tariff.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(brokerTariff.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${brokerTariff.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-tariff.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerTariff.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-tariff.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${brokerTariff.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-tariff.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(brokerTariff.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
