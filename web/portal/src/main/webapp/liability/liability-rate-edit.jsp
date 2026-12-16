<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-rate-edit: liability rate so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Rate" />
</jsp:include>
<div class="qnm-page qnm-liability-rate">
  <h1>Liability Rate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Rate no</th>
      <th>Liability ref</th>
      <th>Vessel name</th>
      <th>Port of loading</th>
      <th>Currency code</th>
      <th>Contact email</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityRateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.rateNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityRate.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="rateNo">Rate no</label>
    <input type="text" id="rateNo" name="rateNo" value="${fn:escapeXml(liabilityRate.rateNo)}" />
    <span class="hint"><fmt:message key="hint.rate-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityRate.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityRate.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-rate.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityRate.vesselName == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRate.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityRate.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-rate.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityRate.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-rate.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(liabilityRate.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityRate.liabilityRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRate.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(liabilityRate.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${liabilityRate.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-rate.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(liabilityRate.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${liabilityRate.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-rate.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityRate.portOfLoading == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRate.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(liabilityRate.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(liabilityRate.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(liabilityRate.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(liabilityRate.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityRate.updatedTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRate.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityRate.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-rate.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityRate.containerCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRate.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityRate.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-rate.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityRate.rateNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-rate.rate-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(liabilityRate.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${liabilityRate.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-rate.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityRate.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-rate.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityRate.rateNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-rate.rate-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(liabilityRate.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(liabilityRate.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${liabilityRate.liabilityRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-rate.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityRate.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-rate.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityRate.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-rate.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityRate.vesselName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRate.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityRate.currencyCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRate.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityRate.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-rate.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityRate.vesselName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRate.vesselName}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
