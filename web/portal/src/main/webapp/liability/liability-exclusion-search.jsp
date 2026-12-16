<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-exclusion-search: liability exclusion once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Exclusion" />
</jsp:include>
<div class="qnm-page qnm-liability-exclusion">
  <h1>Liability Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Liability ref</th>
      <th>Rate pct</th>
      <th>Cancelled flag</th>
      <th>Updated ts</th>
      <th>Settlement date</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityExclusion.lineCount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityExclusion.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityExclusion.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-exclusion.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(liabilityExclusion.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${liabilityExclusion.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-exclusion.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(liabilityExclusion.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${liabilityExclusion.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-exclusion.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityExclusion.treatyRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityExclusion.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityExclusion.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-exclusion.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityExclusion.portOfLoading == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityExclusion.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(liabilityExclusion.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${liabilityExclusion.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-exclusion.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityExclusion.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-exclusion.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityExclusion.portOfLoading == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityExclusion.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityExclusion.exclusionNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityExclusion.exclusionNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityExclusion.liabilityRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityExclusion.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityExclusion.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-exclusion.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityExclusion.expiryDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityExclusion.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityExclusion.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-exclusion.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityExclusion.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-exclusion.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityExclusion.portOfLoading == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityExclusion.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(liabilityExclusion.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(liabilityExclusion.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityExclusion.updatedTs == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityExclusion.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(liabilityExclusion.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityExclusion.updatedTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityExclusion.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityExclusion.exclusionNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityExclusion.liabilityRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityExclusion.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityExclusion.exclusionNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
