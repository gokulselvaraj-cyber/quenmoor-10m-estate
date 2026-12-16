<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-lineslip-edit: offshore lineslip when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Lineslip" />
</jsp:include>
<div class="qnm-page qnm-offshore-lineslip">
  <h1>Offshore Lineslip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Lineslip no</th>
      <th>Offshore ref</th>
      <th>Peril code</th>
      <th>Treaty ref</th>
      <th>Broker ref</th>
      <th>Port of discharge</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreLineslipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.lineslipNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(offshoreLineslip.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${offshoreLineslip.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-lineslip.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreLineslip.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-lineslip.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreLineslip.containerCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLineslip.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreLineslip.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-lineslip.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreLineslip.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-lineslip.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreLineslip.containerCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLineslip.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreLineslip.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-lineslip.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreLineslip.ratePct == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLineslip.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreLineslip.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-lineslip.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreLineslip.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-lineslip.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreLineslip.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-lineslip.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreLineslip.lineCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLineslip.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(offshoreLineslip.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(offshoreLineslip.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreLineslip.treatyRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLineslip.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreLineslip.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-lineslip.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreLineslip.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-lineslip.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreLineslip.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:if test="${offshoreLineslip.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-lineslip.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreLineslip.portOfDischarge == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLineslip.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
