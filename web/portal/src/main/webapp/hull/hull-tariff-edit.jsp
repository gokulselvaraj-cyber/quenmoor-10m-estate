<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-tariff-edit: hull tariff once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Tariff" />
</jsp:include>
<div class="qnm-page qnm-hull-tariff">
  <h1>Hull Tariff</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Tariff no</th>
      <th>Hull ref</th>
      <th>Country code</th>
      <th>Currency code</th>
      <th>Created ts</th>
      <th>Container count</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullTariffList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.tariffNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(hullTariff.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${hullTariff.hullRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(hullTariff.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${hullTariff.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-tariff.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullTariff.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-tariff.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullTariff.containerCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullTariff.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-tariff.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(hullTariff.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(hullTariff.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${hullTariff.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullTariff.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullTariff.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullTariff.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${hullTariff.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-tariff.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullTariff.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullTariff.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-tariff.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullTariff.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(hullTariff.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${hullTariff.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-tariff.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullTariff.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${hullTariff.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-tariff.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullTariff.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-tariff.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullTariff.vesselName == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullTariff.tariffNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-tariff.tariff-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullTariff.countryCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullTariff.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-tariff.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullTariff.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-tariff.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullTariff.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullTariff.tariffNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.tariffNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullTariff.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-tariff.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullTariff.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-tariff.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullTariff.vesselName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullTariff.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-tariff.vessel-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
