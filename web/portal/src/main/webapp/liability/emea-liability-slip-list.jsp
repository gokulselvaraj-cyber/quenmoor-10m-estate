<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-liability-slip-list: emea liability slip for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Liability Slip" />
</jsp:include>
<div class="qnm-page qnm-emea-liability-slip">
  <h1>Emea Liability Slip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Slip no</th>
      <th>Liability ref</th>
      <th>Port of loading</th>
      <th>Country code</th>
      <th>Voyage ref</th>
      <th>Rate pct</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaLiabilitySlipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.slipNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaLiabilitySlip.countryCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilitySlip.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaLiabilitySlip.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${emeaLiabilitySlip.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-slip.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilitySlip.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-slip.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilitySlip.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-slip.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(emeaLiabilitySlip.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${emeaLiabilitySlip.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-slip.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilitySlip.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-slip.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilitySlip.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-slip.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilitySlip.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilitySlip.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaLiabilitySlip.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(emeaLiabilitySlip.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaLiabilitySlip.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaLiabilitySlip.remarks == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilitySlip.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilitySlip.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-slip.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilitySlip.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-slip.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaLiabilitySlip.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${emeaLiabilitySlip.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-slip.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilitySlip.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-slip.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilitySlip.ratePct == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilitySlip.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilitySlip.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-slip.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilitySlip.slipNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-slip.slip-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(emeaLiabilitySlip.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaLiabilitySlip.ratePct == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilitySlip.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaLiabilitySlip.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilitySlip.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaLiabilitySlip.liabilityRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilitySlip.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilitySlip.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-slip.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaLiabilitySlip.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaLiabilitySlip.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
