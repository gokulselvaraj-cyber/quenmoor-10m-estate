<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-tariff-summary: liability tariff so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Tariff" />
</jsp:include>
<div class="qnm-page qnm-liability-tariff">
  <h1>Liability Tariff</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Tariff no</th>
      <th>Liability ref</th>
      <th>Lien flag</th>
      <th>Port of discharge</th>
      <th>Container count</th>
      <th>Broker ref</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityTariffList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.tariffNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(liabilityTariff.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(liabilityTariff.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${liabilityTariff.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-tariff.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityTariff.lienFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTariff.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityTariff.vesselName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTariff.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityTariff.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-tariff.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(liabilityTariff.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(liabilityTariff.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(liabilityTariff.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityTariff.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityTariff.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-tariff.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTariff.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-tariff.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTariff.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-tariff.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTariff.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-tariff.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(liabilityTariff.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${liabilityTariff.tariffNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-tariff.tariff-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTariff.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-tariff.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(liabilityTariff.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${liabilityTariff.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-tariff.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTariff.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-tariff.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(liabilityTariff.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(liabilityTariff.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${liabilityTariff.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-tariff.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTariff.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-tariff.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTariff.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-tariff.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTariff.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-tariff.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTariff.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-tariff.vessel-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
