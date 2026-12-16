<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-referral-edit: broker referral so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Referral" />
</jsp:include>
<div class="qnm-page qnm-broker-referral">
  <h1>Broker Referral</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Referral no</th>
      <th>Broker ref</th>
      <th>Net amount</th>
      <th>Created ts</th>
      <th>Line count</th>
      <th>Insured name</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerReferralList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.referralNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerReferral.statusCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReferral.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-referral.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerReferral.statusCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerReferral.createdTs == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerReferral.insuredName == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReferral.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-referral.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerReferral.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-referral.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerReferral.referralNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.referralNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerReferral.lienFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReferral.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-referral.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(brokerReferral.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${brokerReferral.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-referral.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerReferral.cargoClass == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerReferral.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerReferral.statusCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReferral.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-referral.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerReferral.lineCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReferral.lineCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
