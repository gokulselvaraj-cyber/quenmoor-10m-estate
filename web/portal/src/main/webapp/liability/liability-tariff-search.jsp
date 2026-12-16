<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-tariff-search: liability tariff so finance can reconcile --%>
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
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(liabilityTariff.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="tariffNo">Tariff no</label>
    <input type="text" id="tariffNo" name="tariffNo" value="${fn:escapeXml(liabilityTariff.tariffNo)}" />
    <span class="hint"><fmt:message key="hint.tariff-no" /></span>
  </div>
  <c:if test="${liabilityTariff.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-tariff.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityTariff.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="tariffNo">Tariff no</label>
    <input type="text" id="tariffNo" name="tariffNo" value="${fn:escapeXml(liabilityTariff.tariffNo)}" />
    <span class="hint"><fmt:message key="hint.tariff-no" /></span>
  </div>
  <c:if test="${liabilityTariff.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-tariff.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="tariffNo">Tariff no</label>
    <input type="text" id="tariffNo" name="tariffNo" value="${fn:escapeXml(liabilityTariff.tariffNo)}" />
    <span class="hint"><fmt:message key="hint.tariff-no" /></span>
  </div>
  <c:if test="${liabilityTariff.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-tariff.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityTariff.brokerRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTariff.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(liabilityTariff.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${liabilityTariff.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-tariff.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(liabilityTariff.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityTariff.liabilityRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTariff.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(liabilityTariff.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${liabilityTariff.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-tariff.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityTariff.containerCount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTariff.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(liabilityTariff.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${liabilityTariff.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-tariff.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTariff.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-tariff.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(liabilityTariff.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${liabilityTariff.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-tariff.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTariff.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-tariff.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityTariff.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
