<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-tariff-search: hull tariff once the treaty year rolls over --%>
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
  <c:if test="${hullTariff.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-tariff.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullTariff.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-tariff.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullTariff.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-tariff.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullTariff.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-tariff.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullTariff.tariffNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-tariff.tariff-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullTariff.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-tariff.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullTariff.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-tariff.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullTariff.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${hullTariff.createdBy == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(hullTariff.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${hullTariff.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-tariff.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${hullTariff.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-tariff.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullTariff.containerCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullTariff.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(hullTariff.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${hullTariff.reserveAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullTariff.createdBy == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullTariff.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-tariff.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(hullTariff.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${hullTariff.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-tariff.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullTariff.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-tariff.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullTariff.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${hullTariff.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-tariff.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(hullTariff.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullTariff.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="tariffNo">Tariff no</label>
    <input type="text" id="tariffNo" name="tariffNo" value="${fn:escapeXml(hullTariff.tariffNo)}" />
    <span class="hint"><fmt:message key="hint.tariff-no" /></span>
  </div>
  <c:if test="${hullTariff.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-tariff.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullTariff.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-tariff.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullTariff.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-tariff.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullTariff.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-tariff.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullTariff.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-tariff.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(hullTariff.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(hullTariff.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${hullTariff.vesselName == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullTariff.approvedFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullTariff.reserveAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullTariff.currencyCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTariff.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullTariff.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-tariff.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullTariff.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
