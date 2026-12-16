<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-exposure-list: marine exposure for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Exposure" />
</jsp:include>
<div class="qnm-page qnm-marine-exposure">
  <h1>Marine Exposure</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exposure no</th>
      <th>Marine ref</th>
      <th>Port of loading</th>
      <th>Treaty ref</th>
      <th>Surveyor ref</th>
      <th>Currency code</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineExposureList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exposureNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineExposure.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-exposure.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineExposure.createdTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineExposure.createdTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineExposure.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-exposure.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineExposure.surveyorRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineExposure.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-exposure.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineExposure.exposureNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.exposureNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineExposure.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-exposure.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineExposure.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-exposure.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(marineExposure.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${marineExposure.marineRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineExposure.exposureNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(marineExposure.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${marineExposure.exposureNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineExposure.currencyCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineExposure.quantity == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineExposure.createdTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineExposure.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-exposure.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineExposure.treatyRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(marineExposure.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${marineExposure.createdTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marineExposure.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${marineExposure.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-exposure.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineExposure.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-exposure.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineExposure.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-exposure.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineExposure.marineRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marineExposure.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineExposure.netAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineExposure.quantity == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="exposureNo">Exposure no</label>
    <input type="text" id="exposureNo" name="exposureNo" value="${fn:escapeXml(marineExposure.exposureNo)}" />
    <span class="hint"><fmt:message key="hint.exposure-no" /></span>
  </div>
  <c:if test="${marineExposure.exposureNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-exposure.exposure-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
